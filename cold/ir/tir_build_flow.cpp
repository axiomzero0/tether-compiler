// CEP:FILE: cold/ir/tir_build_flow.cpp
// CEP:WHAT: TirBuilder match and statement lowering: match decision chains with literal pattern constants, guard branches, binding arms, wildcard arms, and a flagged join cell, plus the statement scaffolding of block values, statement dispatch, let/var/const/static bindings, and defer registration.
// CEP:WHY: Match arms need explicit CFG edges in source order so guards and bindings branch deterministically before the flagged join, and the statement walk is the deterministic backbone of body lowering; both stay atomic and separate from the operator-heavy control unit.
// CEP:CLASS: CEP-1
// CEP:STATUS: complete
// CEP:FAILURE: non-literal non-binding patterns, missing arm slots, and unsupported statement kinds emit lower_unsupported_construct; unresolvable declared types and arena exhaustion emit diagnostics through the shared failure path; every failure is a counted diagnostic.
// CEP:ASSUMES: the type checker accepted the construct (match exhaustiveness included); expr_match carries arms either as MatchArm nodes (arms/arm_count) or as arg Exprs with bind_pattern=pattern, lhs=body, rhs=guard; expression statements flow through the expression unit.
// CEP:COST: O(match arms plus statement size) with one arena allocation per instruction; match joins allocate one entry-hoisted cell.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp match, block-expression, statement, binding, and defer cases.

#include "tether/ir/tir.hpp"

#include <cstddef>
#include <utility>
#include <vector>

namespace tether::ir {

namespace {

// CEP:WHAT: Normalizes a match expression's arm list into pattern, guard, and body views.
// CEP:WHY: The parser may encode arms as MatchArm nodes or as argument expressions; one normalization keeps the decision-chain lowering single-pathed.
// CEP:STATUS: complete
// CEP:FAILURE: returns false when neither encoding is present or an arm slot is missing.
// CEP:ASSUMES: the expression encoding carries the guard in rhs, the body in lhs, and the pattern in bind_pattern.
// CEP:COST: O(arms).
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp match cases.
// CEP:ID: TIR-150
struct MatchArmView {
    const ast::Pattern* pattern = nullptr;
    const ast::Expr* guard = nullptr;
    const ast::Expr* body = nullptr;
};
[[nodiscard]] auto collect_match_arms(const ast::Expr& expr,
                                      std::vector<MatchArmView>& arms) noexcept -> bool {
    if (expr.arms != nullptr && expr.arm_count != 0U) {
        for (std::uint32_t index = 0; index < expr.arm_count; ++index) {
            const ast::MatchArm* arm = expr.arms[index];
            if (arm == nullptr || arm->pattern == nullptr || arm->body == nullptr) {
                return false;
            }
            arms.push_back(MatchArmView{arm->pattern, arm->guard, arm->body});
        }
        return true;
    }
    if (expr.args != nullptr && expr.arg_count != 0U) {
        for (std::uint32_t index = 0; index < expr.arg_count; ++index) {
            const ast::Expr* arm = expr.args[index];
            if (arm == nullptr || arm->bind_pattern == nullptr || arm->lhs == nullptr) {
                return false;
            }
            arms.push_back(MatchArmView{arm->bind_pattern, arm->rhs, arm->lhs});
        }
        return true;
    }
    return false;
}

}

// ---------------------------------------------------------------------------
// Match.
// ---------------------------------------------------------------------------

// CEP:WHAT: Materializes the comparison constant of one literal match pattern against the scrutinee type.
// CEP:WHY: Literal arms compare the scrutinee against a constant of the scrutinee's own type, so char, bool, and annotated integer patterns must land on one deterministic TIR constant.
// CEP:STATUS: complete
// CEP:FAILURE: none; unresolvable pattern annotations fall back to the scrutinee type.
// CEP:ASSUMES: the pattern is a literal arm; unit and error scrutinee kinds degrade to u32 so the comparison stays well-typed.
// CEP:COST: O(1) plus one const_int instruction.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp match decision chain case.
// CEP:ID: TIR-144
[[nodiscard]] auto TirBuilder::FunctionState::match_pattern_constant(
    const ast::Pattern& pattern, const TirType& scrutinee) noexcept -> TirValue {
    TirType type = scrutinee;
    if (type.kind == sema::TypeKind::unit || type.kind == sema::TypeKind::error) {
        type.kind = sema::TypeKind::u32;
    }
    std::uint64_t bits = pattern.integer_value;
    if (pattern.pattern_type != nullptr &&
        pattern.pattern_type->kind == ast::NodeKind::type_path) {
        const TirType annotated =
            resolve_named(pattern.pattern_type->name_id, pattern.range);
        if (annotated.kind != sema::TypeKind::error) {
            type = annotated;
        }
    }
    if (type.kind == sema::TypeKind::char_) {
        bits = pattern.char_value;
    }
    if (type.kind == sema::TypeKind::bool_) {
        bits = bits != 0 ? 1U : 0U;
    }
    return emit_const_int(bits, type);
}

// CEP:WHAT: Resolves the discriminant of one enum variant by enum and variant name.
// CEP:WHY: Variant-path match arms compare the scrutinee against the declared discriminant, so lowering needs the variant's numeric identity (TTH-003 section 8.3, implicit discriminants count from zero in declaration order).
// CEP:STATUS: complete
// CEP:FAILURE: returns false when the enum or the variant is unknown; the caller gates the arm with lower_unsupported_construct.
// CEP:ASSUMES: the enum table was collected before function bodies lower.
// CEP:COST: O(variants) per lookup.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp enum-variant match case.
// CEP:ID: TIR-169
[[nodiscard]] auto TirBuilder::FunctionState::enum_variant_discriminant(
    std::uint32_t enum_name_id, std::uint32_t variant_name_id,
    std::uint64_t& out_discriminant) const noexcept -> bool {
    for (const EnumEntry& entry : enums) {
        if (entry.name_id != enum_name_id) {
            continue;
        }
        for (const EnumVariantEntry& variant : entry.variants) {
            if (variant.name_id == variant_name_id) {
                out_discriminant = variant.discriminant;
                return true;
            }
        }
        return false;
    }
    return false;
}

// CEP:WHAT: Lowers a match expression into a decision chain of comparisons per arm in source order, with guard branches, binding arms, wildcard arms, and a flagged join cell.
// CEP:WHY: Match arms need explicit CFG edges in source order; guards become conditional branches on the arm body; exhaustiveness is checked upstream so the final chain block lowers to unreachable defensively.
// CEP:STATUS: complete
// CEP:FAILURE: non-literal non-binding patterns and missing arm slots emit lower_unsupported_construct.
// CEP:ASSUMES: the scrutinee value stays live across the chain; pattern bindings bind the whole scrutinee value.
// CEP:COST: O(arms) blocks plus the merge.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp match cases; conformance positive case.
// CEP:ID: TIR-153
// CEP:WHAT: Binds one variant payload pattern component as a direct load from the enum aggregate's payload region.
// CEP:WHY: Payload arms introduce their binding where the arm is entered — before guards, which may reference it — and the binding stays a direct scalar value load (TTH-003 tagged unions).
// CEP:STATUS: complete
// CEP:FAILURE: a failed load leaves the binding unregistered; the body then reports the name.
// CEP:ASSUMES: the scrutinee cell is dominated by the current block; the pattern component is a plain binding.
// CEP:COST: one load.
// CEP:EVIDENCE: the guarded payload-enum execution rows of tests/exec/hand/.
// CEP:ID: TIR-203
auto TirBuilder::FunctionState::bind_variant_payload(
    TirValue scrutinee_cell, const EnumVariantEntry& variant,
    const ast::Pattern* const* binding_patterns, std::uint32_t pattern_count,
    std::uint64_t payload_offset, const std::vector<std::uint32_t>& payload_offsets) noexcept
    -> void {
    for (std::uint32_t slot = 0U; slot < pattern_count && slot < payload_offsets.size();
         ++slot) {
        const ast::Pattern* binding_pattern = binding_patterns[slot];
        if (binding_pattern == nullptr) {
            continue;
        }
        Binding binding{};
        binding.name_id = binding_pattern->name_id;
        binding.type = variant.payload_types[slot];
        binding.direct = true;
        binding.value = emit_load(scrutinee_cell, variant.payload_types[slot],
                                  payload_offset + payload_offsets[slot]);
        scopes.back().bindings.push_back(binding);
    }
}

// CEP:ID: TIR-212
// CEP:WHAT: Lowers one match expression: scalar enums compare whole discriminant values, payload enums load the discriminant once and compare per arm with payload bindings (guard-visible), literals compare directly, and arm values join through the result-cell protocol.
// CEP:WHY: The match is the enum decision surface; payload arms bind loads from the tagged layout's payload region before guards run so guards can reference the bound value.
// CEP:STATUS: complete
// CEP:FAILURE: non-place aggregate scrutinees, unsupported patterns, and unknown variants emit lower_unsupported_construct.
// CEP:ASSUMES: sema checked exhaustiveness, arm types, and guard shapes; scrutinee aggregates lower to cells.
// CEP:COST: O(arms x pattern size) plus one comparison per arm.
// CEP:EVIDENCE: the enum and payload-enum match rows of tests/exec/hand/.
[[nodiscard]] auto TirBuilder::FunctionState::lower_match(const ast::Expr& expr) noexcept
    -> ExprResult {
    if (expr.lhs == nullptr) {
        return lower_unsupported(expr);
    }
    std::vector<MatchArmView> arms{};
    if (!collect_match_arms(expr, arms) || arms.empty()) {
        return lower_unsupported(expr);
    }
    const ExprResult scrutinee = lower_expr_at(*expr.lhs, TirType{});
    // Payload enums match through their minted aggregate: the scrutinee is
    // a cell, the discriminant loads once at offset zero, and payload arms
    // bind loads from the payload region. Payload-less enums keep the
    // scalar discriminant-value path below.
    const EnumLayout* enum_layout = scrutinee.type.kind == sema::TypeKind::struct_
        ? enum_layout_of(scrutinee.type.name_id) : nullptr;
    if (enum_layout != nullptr && !scrutinee.is_place) {
        return lower_unsupported(expr);
    }
    TirValue enum_discriminant{};
    if (enum_layout != nullptr) {
        TirType discriminant_type{};
        discriminant_type.kind = sema::TypeKind::i32;
        enum_discriminant = emit_load(scrutinee.value, discriminant_type, 0U);
    }
    const std::uint32_t merge_block = new_block();
    TirValue cell{};
    TirType cell_type{};
    bool has_cell = false;
    bool has_type = false;
    std::uint32_t next_test = new_block();
    // The scrutinee block must fall into the first arm test; without this
    // edge the predecessor block of the chain is left without a terminator.
    if (!current_terminated) {
        emit_br(next_test);
    }
    switch_to(next_test);
    const std::size_t arm_total = arms.size();
    for (std::size_t arm_index = 0; arm_index < arm_total; ++arm_index) {
        const MatchArmView& arm = arms[arm_index];
        const bool last_arm = arm_index + 1U == arm_total;
        std::uint32_t body_block = 0;
        std::uint32_t chain_block = new_block();
        push_scope();
        const ast::Pattern& pattern = *arm.pattern;
        const bool payload_arm = enum_layout != nullptr
            && pattern.kind == ast::NodeKind::pattern_path
            && pattern.field_count >= 1U
            && pattern.fields != nullptr;
        if (pattern.kind == ast::NodeKind::pattern_wildcard ||
            pattern.kind == ast::NodeKind::pattern_binding) {
            body_block = new_block();
            if (!current_terminated) {
                emit_br(body_block);
            }
        } else if (payload_arm) {
            // Payload variant arm: compare the loaded discriminant, then
            // bind the payload load in the body.
            const EnumEntry* enum_entry = nullptr;
            for (const EnumEntry& candidate : enums) {
                if (candidate.name_id == enum_layout->enum_name_id) {
                    enum_entry = &candidate;
                    break;
                }
            }
            const EnumVariantEntry* variant = nullptr;
            std::size_t variant_slot = 0U;
            if (enum_entry != nullptr) {
                for (std::size_t slot = 0; slot < enum_entry->variants.size(); ++slot) {
                    const EnumVariantEntry& candidate = enum_entry->variants[slot];
                    if (candidate.name_id == pattern.name_id && candidate.has_payload
                        && candidate.payload_types.size() == pattern.field_count) {
                        variant = &candidate;
                        variant_slot = slot;
                        break;
                    }
                }
            }
            if (variant == nullptr) {
                pop_scope();
                return lower_unsupported(expr);
            }
            TirType discriminant_type{};
            discriminant_type.kind = sema::TypeKind::i32;
            const TirValue constant = emit_const_int(variant->discriminant, discriminant_type);
            const TirValue equals =
                emit_binary(TirOpcode::cmp_eq, enum_discriminant, constant, bool_type());
            // The guard block is created BEFORE the body: TIR blocks emit in
            // id order and values must be defined before use, and the
            // payload binding (emitted in the guard) flows into the body.
            std::uint32_t guard_block = 0U;
            if (arm.guard != nullptr) {
                guard_block = new_block();
            }
            body_block = new_block();
            if (arm.guard != nullptr) {
                emit_cond_branch(equals, guard_block, chain_block);
                switch_to(guard_block);
                // The payload bindings land BEFORE the guard: guards may
                // reference the bound values, and the bindings live in the
                // arm's scope, so the body sees them too.
                bind_variant_payload(scrutinee.value, *variant, pattern.fields,
                                     pattern.field_count, enum_layout->payload_offset,
                                     enum_layout->variant_payload_offsets[variant_slot]);
                const ExprResult guard = lower_expr(*arm.guard, bool_type());
                if (!current_terminated) {
                    emit_cond_branch(guard.value, body_block, chain_block);
                }
            } else {
                emit_cond_branch(equals, body_block, chain_block);
                switch_to(body_block);
                bind_variant_payload(scrutinee.value, *variant, pattern.fields,
                                     pattern.field_count, enum_layout->payload_offset,
                                     enum_layout->variant_payload_offsets[variant_slot]);
            }
        } else if (pattern.kind == ast::NodeKind::pattern_literal) {
            const TirValue constant = match_pattern_constant(pattern, scrutinee.type);
            const TirValue equals =
                emit_binary(TirOpcode::cmp_eq, scrutinee.value, constant, bool_type());
            body_block = new_block();
            if (arm.guard != nullptr) {
                const std::uint32_t guard_block = new_block();
                emit_cond_branch(equals, guard_block, chain_block);
                switch_to(guard_block);
                const ExprResult guard = lower_expr(*arm.guard, bool_type());
                if (!current_terminated) {
                    emit_cond_branch(guard.value, body_block, chain_block);
                }
            } else {
                emit_cond_branch(equals, body_block, chain_block);
            }
        } else if (pattern.kind == ast::NodeKind::pattern_path
                   && pattern.field_count == 0U) {
            // Payload-less variant arms compare the scrutinee against the
            // declared discriminant of the named variant (TTH-003 section
            // 8.3). Aggregate scrutinees compare the loaded discriminant.
            std::uint64_t discriminant = 0U;
            const std::uint32_t enum_id = enum_layout != nullptr
                ? enum_layout->enum_name_id : scrutinee.type.name_id;
            if ((enum_layout == nullptr && scrutinee.type.kind != sema::TypeKind::enum_)
                || !enum_variant_discriminant(enum_id, pattern.name_id, discriminant)) {
                pop_scope();
                return lower_unsupported(expr);
            }
            TirType discriminant_type = scrutinee.type;
            if (enum_layout != nullptr) {
                discriminant_type.kind = sema::TypeKind::i32;
            }
            const TirValue constant = emit_const_int(discriminant, discriminant_type);
            const TirValue compared = enum_layout != nullptr ? enum_discriminant
                                                             : scrutinee.value;
            const TirValue equals =
                emit_binary(TirOpcode::cmp_eq, compared, constant, bool_type());
            body_block = new_block();
            if (arm.guard != nullptr) {
                const std::uint32_t guard_block = new_block();
                emit_cond_branch(equals, guard_block, chain_block);
                switch_to(guard_block);
                const ExprResult guard = lower_expr(*arm.guard, bool_type());
                if (!current_terminated) {
                    emit_cond_branch(guard.value, body_block, chain_block);
                }
            } else {
                emit_cond_branch(equals, body_block, chain_block);
            }
        } else {
            pop_scope();
            return lower_unsupported(expr);
        }
        switch_to(body_block);
        if (pattern.kind == ast::NodeKind::pattern_binding) {
            Binding binding{};
            binding.name_id = pattern.name_id;
            binding.type = scrutinee.type;
            binding.direct = enum_layout == nullptr;
            binding.value = scrutinee.value;
            scopes.back().bindings.push_back(binding);
        }

        ExprResult arm_result = lower_expr(*arm.body, TirType{});
        pop_scope();
        store_join_value(arm_result, cell, has_cell, cell_type, has_type, expr.range);
        if (!current_terminated) {
            emit_br(merge_block);
        }
        switch_to(chain_block);
        static_cast<void>(last_arm);
    }
    if (!current_terminated) {
        emit_unreachable();
    }
    switch_to(merge_block);
    ExprResult result = load_join_value(cell, has_cell, cell_type);
    result.terminated = false;
    return result;
}

// ---------------------------------------------------------------------------
// Statements.
// ---------------------------------------------------------------------------

// CEP:WHAT: Lowers one block as a value-producing expression with its own scope and tail expression.
// CEP:WHY: Block expressions produce their final expression's value (TTH-016 section 3); scope exit runs deferred cleanup in reverse registration order.
// CEP:STATUS: complete
// CEP:FAILURE: statement diagnostics propagate through the sink; a missing tail yields a void result.
// CEP:ASSUMES: statements are parser-produced nodes; the current block is live.
// CEP:COST: O(block size).
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp block-expression cases.
// CEP:ID: TIR-165
auto TirBuilder::FunctionState::lower_block_value(const ast::Block& block) noexcept -> ExprResult {
    push_scope();
    for (std::uint32_t index = 0; index < block.statement_count; ++index) {
        const ast::Node* statement = block.statements != nullptr ? block.statements[index] : nullptr;
        if (statement != nullptr) {
            lower_statement(*statement);
        }
    }
    ExprResult result{};
    if (block.tail_expr != nullptr) {
        TirType expected{};
        expected.kind = sema::TypeKind::error;
        result = lower_expr(*block.tail_expr, expected);
    } else {
        result.is_void = true;
    }
    pop_scope();
    return result;
}

// CEP:WHAT: Lowers one statement node by dispatching to its construct handler.
// CEP:WHY: The statement walk is the deterministic backbone of body lowering; expression-valued statements flow through the expression unit.
// CEP:STATUS: complete
// CEP:FAILURE: unsupported statement kinds emit lower_unsupported_construct.
// CEP:ASSUMES: expression statements are expr_stmt wrappers with the payload in lhs (or bare expression nodes).
// CEP:COST: O(statement size).
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp statement cases.
// CEP:ID: TIR-166
auto TirBuilder::FunctionState::lower_statement(const ast::Node& node) noexcept -> void {
    switch (node.kind) {
    case ast::NodeKind::let_stmt:
    case ast::NodeKind::var_decl:
    case ast::NodeKind::const_decl:
    case ast::NodeKind::static_decl:
        lower_var_decl(static_cast<const ast::VarDecl&>(node));
        return;
    case ast::NodeKind::defer_stmt:
        lower_defer(static_cast<const ast::DeferStmt&>(node));
        return;
    case ast::NodeKind::block:
        static_cast<void>(lower_block_value(static_cast<const ast::Block&>(node)));
        return;
    default:
        break;
    }
    if (ast::is_expression(node.kind)) {
        TirType expected{};
        expected.kind = sema::TypeKind::error;
        static_cast<void>(lower_expr(static_cast<const ast::Expr&>(node), expected));
        return;
    }
    if (node.kind == ast::NodeKind::expr_stmt) {
        // expr_stmt wrappers carry their payload in lhs per the parser contract.
        const auto& stmt = static_cast<const ast::Expr&>(node);
        if (stmt.lhs != nullptr) {
            TirType expected{};
            expected.kind = sema::TypeKind::error;
            static_cast<void>(lower_expr(*stmt.lhs, expected));
        }
        return;
    }
    fail(core::DiagId::lower_unsupported_construct, node.range);
}

// CEP:WHAT: Lowers one let, var, const, or static declaration into a binding with its initializer.
// CEP:WHY: Mutable bindings own an entry-hoisted cell; immutable ones bind their value directly; the declared type is authoritative (no inference).
// CEP:STATUS: complete
// CEP:FAILURE: unresolvable types and arena exhaustion emit diagnostics through the shared failure path.
// CEP:ASSUMES: the declared type is always present (parser and typechecker enforce it).
// CEP:COST: O(initializer size) plus one cell per mutable binding.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp binding cases.
// CEP:ID: TIR-167
auto TirBuilder::FunctionState::lower_var_decl(const ast::VarDecl& var) noexcept -> void {
    const TirType declared = resolve_type(var.declared_type);
    ExprResult initializer{};
    initializer.is_void = true;
    if (var.initializer != nullptr) {
        initializer = lower_expr(*var.initializer, declared);
    }
    // Discarded bindings still evaluate the initializer.
    if (var.is_let_underscore || var.name_id == 0U) {
        return;
    }
    Binding binding{};
    binding.name_id = var.name_id;
    binding.type = declared;
    if (is_aggregate_kind(declared.kind)) {
        // Aggregate-typed bindings are cell-backed places under the
        // aggregate value protocol. A literal initializer already allocated its
        // cell, so the binding adopts it — an alloca plus store here would
        // wrap the cell's ADDRESS as the aggregate's field bits and every
        // later field access would read pointer garbage. A place-typed
        // initializer (a whole-binding read) is a cell reference, copied
        // through one aggregate load plus one store; a value initializer (a
        // call returning an aggregate) stores its inline value. Either way
        // the binding owns fresh storage.
        binding.direct = false;
        const bool literal_init = var.initializer != nullptr
            && (var.initializer->kind == ast::NodeKind::expr_struct
                || var.initializer->kind == ast::NodeKind::expr_tuple
                || var.initializer->kind == ast::NodeKind::expr_array)
            && !initializer.is_void && initializer.value.id != 0U;
        if (literal_init) {
            binding.value = initializer.value;
        } else if (initializer.is_void || initializer.value.id == 0U) {
            binding.value = emit_alloca(declared, 0);
        } else {
            binding.value = emit_alloca(declared, 0);
            const TirValue stored = materialize_value(initializer);
            if (stored.id != 0U) {
                emit_store(binding.value, stored, 0, 0);
            }
        }
    } else if (var.is_mut) {
        binding.direct = false;
        binding.value = emit_alloca(declared, 0);
        if (!initializer.is_void && initializer.value.id != 0U) {
            emit_store(binding.value, initializer.value, 0, 0);
        }
    } else {
        binding.direct = true;
        binding.value = initializer.value;
    }
    if (!scopes.empty()) {
        scopes.back().bindings.push_back(binding);
    }
}

// CEP:WHAT: Registers one defer action with the scope snapshot it will run against.
// CEP:WHY: Deferred cleanup runs against the captured bindings of its registration scope, exactly once per exit edge (TTH-004 section 10.7).
// CEP:STATUS: complete
// CEP:FAILURE: none beyond the action's own lowering at exit time.
// CEP:ASSUMES: the action is an expression node.
// CEP:COST: O(1) registration.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp defer case.
// CEP:ID: TIR-168
auto TirBuilder::FunctionState::lower_defer(const ast::DeferStmt& defer) noexcept -> void {
    DeferItem item{};
    item.action = defer.action;
    item.snapshot = snapshot_scopes();
    item.spent = false;
    defers.push_back(std::move(item));
}

}  // namespace tether::ir
