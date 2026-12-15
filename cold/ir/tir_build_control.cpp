// CEP:FILE: cold/ir/tir_build_control.cpp
// CEP:WHAT: TirBuilder control-flow lowering: short-circuit logical operators, if/else chains, loop and while headers with labeled break/continue, return, and question-operator propagation, plus named-type resolution and the result-cell join protocol shared with the flow unit.
// CEP:WHY: Conditional joins need one flagged cell, exactly one flagged store per predecessor edge, and a merge block that opens with the join load so emission can build phis; ordinary control flow must map to explicit CFG blocks with deterministic ids (TTH-005 section 32 amendment).
// CEP:CLASS: CEP-1
// CEP:STATUS: complete
// CEP:FAILURE: unsupported constructs emit lower_unsupported_construct; edge cell-type mismatches emit type_mismatch; every failure is a counted diagnostic.
// CEP:ASSUMES: the type checker accepted the construct. expr_if uses lhs=condition, body=then-block, rhs=else; loop labels ride has_label/label_id on loop, break, and continue nodes; break/continue values ride lhs with rhs as fallback.
// CEP:COST: O(control-flow size) with one arena allocation per instruction; joins allocate one entry-hoisted cell.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp short-circuit, if, loop, return, and question cases.

#include "tether/ir/tir.hpp"

#include <cstddef>

#include "tether/parser/parser.hpp"

namespace tether::ir {

namespace {
// Range inclusive flag mirrors the parser's encoding for ..= ranges.
constexpr std::uint32_t k_range_inclusive = tether::parser::expr_flags::k_range_inclusive;
}  // namespace

// ---------------------------------------------------------------------------
// Logical operators and if/else.
// ---------------------------------------------------------------------------

// CEP:WHAT: Lowers && and || with explicit short-circuit blocks and a flagged join cell.
// CEP:WHY: Logical operators must not evaluate the right operand unconditionally; the join protocol gives emission the phi.
// CEP:STATUS: complete
// CEP:FAILURE: none beyond operand diagnostics.
// CEP:ASSUMES: operands are of bool type (checked upstream).
// CEP:COST: two blocks plus a join cell.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp short-circuit cases.
// CEP:ID: TIR-151
[[nodiscard]] auto TirBuilder::FunctionState::lower_short_circuit(
    const ast::Expr& expr, ast::BinaryOp op) noexcept -> ExprResult {
    const ExprResult lhs = lower_expr(*expr.lhs, bool_type());
    const std::uint32_t rhs_block = new_block();
    const std::uint32_t short_block = new_block();
    const std::uint32_t merge_block = new_block();
    if (op == ast::BinaryOp::and_and) {
        emit_cond_branch(lhs.value, rhs_block, short_block);
    } else {
        emit_cond_branch(lhs.value, short_block, rhs_block);
    }
    switch_to(short_block);
    TirValue cell{};
    TirType cell_type = bool_type();
    bool has_cell = false;
    bool has_type = true;
    ExprResult short_result{};
    short_result.value = emit_const_bool(op == ast::BinaryOp::or_or);
    short_result.type = bool_type();
    short_result.is_void = false;
    store_join_value(short_result, cell, has_cell, cell_type, has_type, expr.range);
    if (!current_terminated) {
        emit_br(merge_block);
    }
    switch_to(rhs_block);
    ExprResult rhs = lower_expr(*expr.rhs, bool_type());
    store_join_value(rhs, cell, has_cell, cell_type, has_type, expr.range);
    if (!current_terminated) {
        emit_br(merge_block);
    }
    switch_to(merge_block);
    ExprResult result = load_join_value(cell, has_cell, cell_type);
    result.terminated = false;
    return result;
}

// CEP:WHAT: Lowers an if expression with explicit then, else, and merge blocks and a flagged join cell.
// CEP:WHY: Conditional joins need one store per edge so emission builds a phi of the arm values; else-if chains nest through recursive dispatch.
// CEP:STATUS: complete
// CEP:FAILURE: missing else with a value-producing then emits lower_unsupported_construct.
// CEP:ASSUMES: lhs=condition, body=then block, rhs=else per the parser convention.
// CEP:COST: two blocks plus a merge.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp if cases.
// CEP:ID: TIR-152
[[nodiscard]] auto TirBuilder::FunctionState::lower_if(const ast::Expr& expr) noexcept
    -> ExprResult {
    const ast::Expr* condition = expr.lhs != nullptr ? expr.lhs : expr.callee;
    if (condition == nullptr || expr.body == nullptr) {
        return lower_unsupported(expr);
    }
    const ExprResult cond = lower_expr_at(*condition, bool_type());
    const std::uint32_t then_block = new_block();
    const std::uint32_t else_block = new_block();
    const std::uint32_t merge_block = new_block();
    emit_cond_branch(cond.value, then_block, else_block);

    switch_to(then_block);
    push_scope();
    ExprResult then_result = lower_block_value(*static_cast<const ast::Block*>(expr.body));
    pop_scope();
    TirValue cell{};
    TirType cell_type{};
    bool has_cell = false;
    bool has_type = false;
    store_join_value(then_result, cell, has_cell, cell_type, has_type, expr.range);
    if (!current_terminated) {
        emit_br(merge_block);
    }

    switch_to(else_block);
    ExprResult else_result{};
    else_result.is_void = true;
    if (expr.rhs != nullptr) {
        push_scope();
        if (expr.rhs->kind == ast::NodeKind::expr_if) {
            else_result = lower_if(*static_cast<const ast::Expr*>(expr.rhs));
        } else {
            else_result = expr.rhs->body != nullptr
                              ? lower_block_value(*static_cast<const ast::Block*>(expr.rhs->body))
                              : lower_unsupported(*expr.rhs);
        }
        pop_scope();
        store_join_value(else_result, cell, has_cell, cell_type, has_type, expr.range);
        if (!current_terminated) {
            emit_br(merge_block);
        }
    } else {
        if (!then_result.is_void && !then_result.terminated) {
            fail(core::DiagId::lower_unsupported_construct, expr.range);
        }
        // An else-less if still falls through its empty else edge into the
        // merge block; without this edge the else block has no terminator.
        if (!current_terminated) {
            emit_br(merge_block);
        }
    }

    switch_to(merge_block);
    ExprResult result = load_join_value(cell, has_cell, cell_type);
    result.terminated = false;
    return result;
}

// ---------------------------------------------------------------------------
// Loops, labeled break/continue, return.
// ---------------------------------------------------------------------------

// CEP:WHAT: Lowers loop and while expressions with header, body, and merge blocks, the back edge, labeled loop contexts, and break-value join cells; a plain loop's header unconditionally enters the body and its merge stays open when any break targets it.
// CEP:WHY: Loops are the only backward edges in safe Tether; break values flow through the same join protocol as if/match; labels let break/continue target enclosing loops. A plain loop has no header test, so the header must still carry a terminator (an unconditional entry branch) or the emitted module fails LLVM verification; and because only break edges enter the merge, an unbroken plain loop is honestly unreachable past its exit while a broken one keeps the merge open for those edges.
// CEP:STATUS: complete
// CEP:FAILURE: malformed loops emit lower_unsupported_construct; for loops route to the counted-loop lowering when the iterable is an integer range.
// CEP:ASSUMES: lhs=condition for while, body=body block; loop labels ride has_label/label_id; lower_break records broke on the targeted context.
// CEP:COST: two blocks plus a merge per loop.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp loop cases; the plain-loop-break unit case and conformance row.
// CEP:ID: TIR-154
[[nodiscard]] auto TirBuilder::FunctionState::lower_loop_expr(const ast::Expr& expr) noexcept
    -> ExprResult {
    const bool is_while = expr.kind == ast::NodeKind::expr_while;
    const bool is_for = expr.kind == ast::NodeKind::expr_for;
    if (is_for) {
        return lower_for_counted(expr);
    }
    const ast::Expr* condition =
        is_while ? (expr.lhs != nullptr ? expr.lhs : expr.callee) : nullptr;
    if (expr.body == nullptr || (is_while && condition == nullptr)) {
        return lower_unsupported(expr);
    }
    const std::uint32_t header_block = new_block();
    const std::uint32_t body_block = new_block();
    const std::uint32_t merge_block = new_block();
    emit_br(header_block);
    if (is_while) {
        switch_to(header_block);
        const ExprResult cond = lower_expr_at(*condition, bool_type());
        emit_cond_branch(cond.value, body_block, merge_block);
    } else {
        // A plain loop's header has no test: the only way out is break, and
        // the only way back is the back edge, so the header unconditionally
        // enters the body. Without this branch the header carries no
        // terminator and the emitted module fails LLVM verification.
        switch_to(header_block);
        emit_br(body_block);
    }
    switch_to(body_block);
    LoopContext context{};
    context.break_block = merge_block;
    context.continue_block = header_block;
    context.label_id = expr.has_label ? expr.label_id : 0U;
    context.defer_depth = defers.size();
    loops.push_back(context);
    push_scope();
    static_cast<void>(lower_block_value(*static_cast<const ast::Block*>(expr.body)));
    pop_scope();
    const bool has_cell = loops.back().has_cell;
    const TirValue cell = loops.back().cell;
    const TirType cell_type = loops.back().cell_type;
    const bool broke = loops.back().broke;
    loops.pop_back();
    if (!current_terminated) {
        emit_br(header_block);
    }
    switch_to(merge_block);
    if (has_cell) {
        ExprResult result = load_join_value(cell, true, cell_type);
        result.terminated = false;
        return result;
    }
    if (!is_while) {
        // A plain loop diverges unless a break left the merge block open:
        // only break edges enter the merge, so an unbroken loop is genuinely
        // unreachable past its exit and the terminator says so honestly.
        if (broke) {
            ExprResult result{};
            result.type.kind = sema::TypeKind::unit;
            return result;
        }
        emit_unreachable();
    }
    ExprResult result{};
    result.type.kind = sema::TypeKind::unit;
    return result;
}

// CEP:WHAT: Lowers a for loop over an integer range or a plain integer bound as a counted loop with a counter cell, a latch block that alone advances the counter, and, for inclusive ranges, a latch exit at the end value before the increment can wrap.
// CEP:WHY: The 0.1 counted-loop family needs no iterator trait (TTH-016-OQ-022): an integer iterable iterates 0..bound and a range iterable uses its declared endpoints, with an inclusive bound when the range carries the inclusive flag; the pattern binds the current counter value each iteration. Continue edges and the natural back edge must both land in one latch so the wrapping increment runs on both paths (a continue straight to the header would never advance the counter and would loop forever), and an inclusive range covering the type maximum must exit when the counter equals the end value (cmp_eq) before the wrapping increment can restart the range; exclusive ranges keep the cmp_lt header test alone.
// CEP:STATUS: complete
// CEP:FAILURE: array or slice iterables, non-binding patterns, and missing endpoints emit lower_unsupported_construct.
// CEP:ASSUMES: bind_pattern names the counter (pattern_binding) or is a wildcard; the type checker verified integer endpoints of one type; in 0.1 loop labels attach to plain `loop` only, so a for loop carries no label and its loop context keeps label_id 0; break/continue ride the loop context.
// CEP:COST: one counter cell, one comparison per test (plus one latch comparison for inclusive ranges), and four blocks per loop.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp counted-loop and continue-latch cases (for_counted_loop, for_continue_latch).
// CEP:ID: TIR-170
[[nodiscard]] auto TirBuilder::FunctionState::lower_for_counted(const ast::Expr& expr) noexcept
    -> ExprResult {
    const ast::Expr* iterable = expr.lhs;
    if (expr.body == nullptr || iterable == nullptr) {
        return lower_unsupported(expr);
    }
    const bool is_range = iterable->kind == ast::NodeKind::expr_range;
    const ast::Expr* bound_expr = nullptr;
    if (is_range) {
        if (iterable->lhs == nullptr || iterable->rhs == nullptr) {
            return lower_unsupported(expr);
        }
    } else {
        bound_expr = iterable;
    }
    const bool has_pattern = expr.bind_pattern != nullptr
        && expr.bind_pattern->kind == ast::NodeKind::pattern_binding;
    const bool has_wildcard = expr.bind_pattern != nullptr
        && expr.bind_pattern->kind == ast::NodeKind::pattern_wildcard;
    if (expr.bind_pattern != nullptr && !has_pattern && !has_wildcard) {
        return lower_unsupported(expr);
    }
    // Endpoints: an explicit range lowers both; a bare integer bound starts
    // from a zero constant of the same type (the 0..bound reading).
    const ExprResult end_result = lower_expr_at(
        is_range ? *iterable->rhs : *bound_expr, TirType{});
    if (end_result.is_void || end_result.value.id == 0) {
        return lower_unsupported(expr);
    }
    ExprResult start_result{};
    if (is_range) {
        start_result = lower_expr_at(*iterable->lhs, end_result.type);
        if (start_result.is_void || start_result.value.id == 0) {
            return lower_unsupported(expr);
        }
    } else {
        start_result.type = end_result.type;
        start_result.value = emit_const_int(0U, end_result.type);
        start_result.is_void = false;
    }
    // Counter cell: entry-hoisted alloca holding the current index. It
    // receives plain stores on every advancing path, so it is an ordinary
    // cell with flag 0; k_flag_result_cell is reserved for join cells.
    const TirValue counter_cell = emit_alloca(end_result.type, 0U);
    emit_store(counter_cell, start_result.value, 0, 0);
    const std::uint32_t header_block = new_block();
    const std::uint32_t body_block = new_block();
    const std::uint32_t latch_block = new_block();
    const std::uint32_t merge_block = new_block();
    emit_br(header_block);
    switch_to(header_block);
    const TirValue current = emit_load(counter_cell, end_result.type, 0);
    const bool inclusive = (iterable->flags & k_range_inclusive) != 0U;
    const TirValue condition = emit_binary(
        inclusive ? TirOpcode::cmp_le : TirOpcode::cmp_lt,
        current, end_result.value, bool_type());
    emit_cond_branch(condition, body_block, merge_block);
    switch_to(body_block);
    LoopContext context{};
    context.break_block = merge_block;
    // Continue targets the latch, never the header: the counter increment
    // lives in the latch and must run on the continue path too.
    context.continue_block = latch_block;
    context.label_id = 0U;
    context.defer_depth = defers.size();
    loops.push_back(context);
    push_scope();
    if (has_pattern) {
        Binding binding{};
        binding.name_id = expr.bind_pattern->name_id;
        binding.type = end_result.type;
        binding.direct = true;
        binding.value = current;
        scopes.back().bindings.push_back(binding);
    }
    static_cast<void>(lower_block_value(*static_cast<const ast::Block*>(expr.body)));
    pop_scope();
    const bool has_cell = loops.back().has_cell;
    const TirValue cell = loops.back().cell;
    const TirType cell_type = loops.back().cell_type;
    loops.pop_back();
    if (!current_terminated) {
        emit_br(latch_block);
    }
    // The latch alone advances the counter: the natural back edge lands here
    // after the body, the continue edge lands here from inside the body, and
    // the wrapping increment runs exactly once per iteration on both paths.
    switch_to(latch_block);
    if (inclusive) {
        // The body just ran with `current`: when it ran the end value, the
        // inclusive range is complete, so exit here BEFORE the advancing
        // increment. Testing the advanced counter instead (next == end)
        // exits one iteration early — the body never runs i == end — and
        // an end value at the type maximum still cannot wrap around and
        // restart the range, because the wrap only happens on the path
        // after this exit already fired.
        const TirValue done = emit_binary(TirOpcode::cmp_eq, current,
                                          end_result.value, bool_type());
        const std::uint32_t advance_block = new_block();
        emit_cond_branch(done, merge_block, advance_block);
        switch_to(advance_block);
    }
    const TirValue next = emit_binary(TirOpcode::wrapping_add, current,
                                      emit_const_int(1U, end_result.type),
                                      end_result.type);
    emit_store(counter_cell, next, 0, 0);
    emit_br(header_block);
    switch_to(merge_block);
    if (has_cell) {
        ExprResult result = load_join_value(cell, true, cell_type);
        result.terminated = false;
        return result;
    }
    ExprResult result{};
    result.type.kind = sema::TypeKind::unit;
    return result;
}

// CEP:WHAT: Lowers break, storing an optional break value into the loop's join cell and honoring loop labels.
// CEP:WHY: Labeled break must target the matching enclosing loop's exit block; break values ride the same result-cell protocol as expression joins.
// CEP:STATUS: complete
// CEP:FAILURE: break outside a loop or with an unknown label emits lower_unsupported_construct; mismatched break-value cell types emit type_mismatch.
// CEP:ASSUMES: the break value is lowered before the target context is resolved so nested loops cannot invalidate the context pointer.
// CEP:COST: one store plus one branch.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp loop and labeled-break cases.
// CEP:ID: TIR-155
[[nodiscard]] auto TirBuilder::FunctionState::lower_break(const ast::Expr& expr) noexcept
    -> ExprResult {
    if (loops.empty()) {
        return lower_unsupported(expr);
    }
    const ast::Expr* value = expr.lhs != nullptr ? expr.lhs : expr.rhs;
    const bool outer_has_cell = loops.back().has_cell;
    const TirType outer_cell_type = loops.back().cell_type;
    ExprResult result{};
    if (value != nullptr) {
        result = lower_expr_at(*value, outer_has_cell ? outer_cell_type : TirType{});
    }
    LoopContext* context = nullptr;
    for (std::size_t depth = loops.size(); depth > 0; --depth) {
        LoopContext& candidate = loops[depth - 1U];
        if (expr.has_label) {
            if (candidate.label_id == expr.label_id) {
                context = &candidate;
                break;
            }
            continue;
        }
        context = &candidate;
        break;
    }
    if (context == nullptr) {
        return lower_unsupported(expr);
    }
    if (value != nullptr && !result.is_void && result.value.id != 0) {
        if (!context->has_cell) {
            context->cell = emit_alloca(result.type, k_flag_result_cell);
            context->cell_type = result.type;
            context->has_cell = true;
        } else if (context->cell_type.kind != result.type.kind) {
            fail(core::DiagId::type_mismatch, expr.range);
            ExprResult error{};
            error.type.kind = sema::TypeKind::error;
            return error;
        }
        emit_store(context->cell, result.value, 0, k_flag_result_store);
    }
    run_defers_to(context->defer_depth);
    context->broke = true;
    emit_br(context->break_block);
    ExprResult terminated{};
    terminated.type.kind = sema::TypeKind::never;
    terminated.terminated = true;
    return terminated;
}

// CEP:WHAT: Lowers continue, branching to the matching loop's header and honoring labels.
// CEP:WHY: Continue edges close the loop back edge through the header so the condition re-evaluates.
// CEP:STATUS: complete
// CEP:FAILURE: continue outside a loop or with an unknown label emits lower_unsupported_construct.
// CEP:ASSUMES: no pending loop-context pointers across the defer run.
// CEP:COST: one branch.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp loop cases.
// CEP:ID: TIR-156
[[nodiscard]] auto TirBuilder::FunctionState::lower_continue(const ast::Expr& expr) noexcept
    -> ExprResult {
    if (loops.empty()) {
        return lower_unsupported(expr);
    }
    std::size_t target = loops.size();
    for (std::size_t depth = loops.size(); depth > 0; --depth) {
        if (!expr.has_label || loops[depth - 1U].label_id == expr.label_id) {
            target = depth - 1U;
            break;
        }
    }
    if (target == loops.size()) {
        return lower_unsupported(expr);
    }
    const std::size_t defer_depth = loops[target].defer_depth;
    const std::uint32_t continue_block = loops[target].continue_block;
    run_defers_to(defer_depth);
    emit_br(continue_block);
    ExprResult terminated{};
    terminated.type.kind = sema::TypeKind::never;
    terminated.terminated = true;
    return terminated;
}

// CEP:WHAT: Lowers return with its operand list and the enclosing scope's defers.
// CEP:WHY: Explicit returns carry the value through the documented ret operand protocol; defers run on every exit edge.
// CEP:STATUS: complete
// CEP:FAILURE: none beyond operand diagnostics.
// CEP:ASSUMES: break/return values ride lhs with rhs as fallback.
// CEP:COST: one ret plus defer bodies.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp return cases.
// CEP:ID: TIR-157
[[nodiscard]] auto TirBuilder::FunctionState::lower_return(const ast::Expr& expr) noexcept
    -> ExprResult {
    const ast::Expr* value = expr.lhs != nullptr ? expr.lhs : expr.rhs;
    if (value != nullptr) {
        const ExprResult result = lower_expr_at(*value, function->return_type);
        if (!result.is_void && result.value.id != 0) {
            const TirValue returned = materialize_value(result);
            if (returned.id == 0U) {
                fail(core::DiagId::lower_unsupported_construct, expr.range);
                ExprResult error{};
                error.type.kind = sema::TypeKind::error;
                return error;
            }
            run_defers_to(0);
            emit_return(returned, true);
            ExprResult terminated{};
            terminated.type.kind = sema::TypeKind::never;
            terminated.terminated = true;
            return terminated;
        }
    }
    run_defers_to(0);
    emit_return(TirValue{}, false);
    ExprResult terminated{};
    terminated.type.kind = sema::TypeKind::never;
    terminated.terminated = true;
    return terminated;
}

// ---------------------------------------------------------------------------
// Question-operator propagation.
// ---------------------------------------------------------------------------

// CEP:WHAT: Lowers `?` on enum-shaped values: a discriminant test against the success variant (Ok/Some default to their declared discriminant, otherwise 0), an error edge that returns the error value, and a success edge through the flagged join cell.
// CEP:WHY: Propagation must be explicit control flow so emission sees the trap edge; the join protocol keeps the success value uniform with other joins.
// CEP:STATUS: complete
// CEP:FAILURE: non-enum operands emit lower_unsupported_construct; 0.1 TIR carries no payload extraction, so the error path returns the scrutinee value itself.
// CEP:ASSUMES: enum discriminants were collected in declaration order; payload-less enums compare by whole value.
// CEP:COST: one comparison, two blocks, one join cell.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp question cases.
// CEP:ID: TIR-158
[[nodiscard]] auto TirBuilder::FunctionState::lower_question(const ast::Expr& expr) noexcept
    -> ExprResult {
    if (expr.lhs == nullptr) {
        return lower_unsupported(expr);
    }
    const ExprResult operand = lower_expr_at(*expr.lhs, TirType{});
    if (operand.is_void || operand.value.id == 0 ||
        operand.type.kind != sema::TypeKind::enum_) {
        return lower_unsupported(expr);
    }
    const std::uint64_t success_discriminant =
        enum_success_discriminant(operand.type.name_id);
    const TirValue success_constant = emit_const_int(success_discriminant, operand.type);
    const TirValue test =
        emit_binary(TirOpcode::cmp_eq, operand.value, success_constant, bool_type());
    const std::uint32_t ok_block = new_block();
    const std::uint32_t err_block = new_block();
    const std::uint32_t merge_block = new_block();
    emit_cond_branch(test, ok_block, err_block);
    switch_to(err_block);
    run_defers_to(0);
    emit_return(operand.value, true);
    switch_to(ok_block);
    const TirValue cell = emit_alloca(operand.type, k_flag_result_cell);
    emit_store(cell, operand.value, 0, k_flag_result_store);
    emit_br(merge_block);
    switch_to(merge_block);
    ExprResult result = load_join_value(cell, true, operand.type);
    result.terminated = false;
    return result;
}

// ---------------------------------------------------------------------------
// Type resolution, named-type lookup, and the result-cell join protocol.
// ---------------------------------------------------------------------------

// CEP:WHAT: Resolves a declaration name to its TIR type using the struct, enum, union, and learned-kind tables.
// CEP:WHY: Named nominal types carry their kind from the declaration tables so aggregate layout and enum discriminants resolve without inference.
// CEP:STATUS: complete
// CEP:FAILURE: unknown names emit type_unknown and return the error kind, which downstream lowering rejects loudly.
// CEP:ASSUMES: populate tables ran before any function body lowering.
// CEP:COST: O(table size) per lookup.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp named-type cases.
// CEP:ID: TIR-160
auto TirBuilder::FunctionState::resolve_named(std::uint32_t name_id,
                                              const core::SourceRange& range) noexcept -> TirType {
    TirType resolved{};
    // Monomorphization: a bare parameter name inside a generic instance
    // (fn id<T>(x: T) writes T as a plain type_path, not type_generic)
    // resolves through the active generic bindings before the declaration
    // tables — the binding IS the concrete specialized type.
    for (const auto& [binding_name, binding_type] : generic_bindings) {
        if (binding_name == name_id) {
            return binding_type;
        }
    }
    for (const StructEntry& entry : structs) {
        if (entry.name_id == name_id) {
            resolved.kind = sema::TypeKind::struct_;
            resolved.name_id = name_id;
            return resolved;
        }
    }
    for (const EnumEntry& entry : enums) {
        if (entry.name_id == name_id) {
            // A payload-carrying enum is a tagged aggregate: values mint the
            // {discriminant, payload region} layout; payload-less enums stay
            // scalar (an i32 discriminant value).
            for (const EnumVariantEntry& variant : entry.variants) {
                if (variant.has_payload) {
                    return enum_aggregate_type(name_id);
                }
            }
            resolved.kind = sema::TypeKind::enum_;
            resolved.name_id = name_id;
            return resolved;
        }
    }
    for (const std::uint32_t union_id : union_ids) {
        if (union_id == name_id) {
            resolved.kind = sema::TypeKind::union_;
            resolved.name_id = name_id;
            return resolved;
        }
    }
    for (const auto& [learned_id, kind] : learned_kinds) {
        if (learned_id == name_id) {
            resolved.kind = kind;
            resolved.name_id = name_id;
            return resolved;
        }
    }
    fail(core::DiagId::type_unknown, range);
    resolved.kind = sema::TypeKind::error;
    return resolved;
}

// CEP:WHAT: Resolves a source type expression onto the canonical TIR type recursively.
// CEP:WHY: Every declaration and conversion needs one canonical lowering type; primitives match through the name-text hook, aggregates through the declaration tables.
// CEP:STATUS: complete
// CEP:FAILURE: unknown names or missing elements return the error kind; recursion depth is bounded by the parse limit.
// CEP:ASSUMES: the resolver hook can render primitive spellings.
// CEP:COST: O(type expression size).
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp type-resolution cases.
// CEP:ID: TIR-161
auto TirBuilder::FunctionState::resolve_type(const ast::TypeExpr* type_expr) noexcept -> TirType {
    TirType resolved{};
    if (type_expr == nullptr) {
        resolved.kind = sema::TypeKind::error;
        return resolved;
    }
    switch (type_expr->kind) {
    case ast::NodeKind::type_path: {
        std::string_view text;
        if (resolver != nullptr && resolver(resolver_context, type_expr->name_id, &text)) {
            for (const auto& mapping : k_primitive_names) {
                if (mapping.text == text) {
                    resolved.kind = mapping.kind;
                    return resolved;
                }
            }
        }
        return resolve_named(type_expr->name_id, type_expr->range);
    }
    case ast::NodeKind::type_generic:
        // A generic parameter resolves through the active instance bindings
        // (monomorphization): a bound name takes its substituted concrete
        // type, so bodies, parameter types, and size_of/align_of arguments
        // all specialize per instantiation. Unbound names keep the
        // generic_param kind — reachable only while resolving a generic
        // original's signature, which never lowers into the module.
        for (const auto& [binding_name, binding_type] : generic_bindings) {
            if (binding_name == type_expr->name_id) {
                return binding_type;
            }
        }
        resolved.kind = sema::TypeKind::generic_param;
        resolved.name_id = type_expr->name_id;
        return resolved;
    case ast::NodeKind::type_ref:
    case ast::NodeKind::type_ptr: {
        resolved.kind = type_expr->kind == ast::NodeKind::type_ref
            ? (type_expr->is_mut ? sema::TypeKind::ref_mut : sema::TypeKind::ref_shared)
            : sema::TypeKind::raw_ptr;
        resolved.name_id = type_expr->name_id;
        if (type_expr->element != nullptr) {
            TirType* element = arena->make<TirType>();
            if (element == nullptr) {
                arena_failed = true;
                resolved.kind = sema::TypeKind::error;
                return resolved;
            }
            *element = resolve_type(type_expr->element);
            resolved.element = element;
        }
        return resolved;
    }
    case ast::NodeKind::type_array:
        resolved.kind = sema::TypeKind::array;
        resolved.array_length = type_expr->const_value;
        if (type_expr->element != nullptr) {
            TirType* element = arena->make<TirType>();
            if (element == nullptr) {
                arena_failed = true;
                resolved.kind = sema::TypeKind::error;
                return resolved;
            }
            *element = resolve_type(type_expr->element);
            resolved.element = element;
        }
        return resolved;
    case ast::NodeKind::type_slice:
        resolved.kind = sema::TypeKind::slice;
        if (type_expr->element != nullptr) {
            TirType* element = arena->make<TirType>();
            if (element == nullptr) {
                arena_failed = true;
                resolved.kind = sema::TypeKind::error;
                return resolved;
            }
            *element = resolve_type(type_expr->element);
            resolved.element = element;
        }
        return resolved;
    case ast::NodeKind::type_tuple: {
        if (type_expr->args == nullptr || type_expr->arg_count == 0U) {
            resolved.kind = sema::TypeKind::unit;
            return resolved;
        }
        // Tuples mint positional struct entries: the TIR identity is an
        // anonymous aggregate addressed by index, and every aggregate path
        // (layout, offsets, place protocol, ABI) already runs through the
        // struct table.
        std::vector<TirType> members{};
        members.reserve(type_expr->arg_count);
        for (std::uint32_t index = 0U; index < type_expr->arg_count; index += 1U) {
            const ast::TypeExpr* member =
                type_expr->args[index] != nullptr ? type_expr->args[index] : nullptr;
            members.push_back(member != nullptr ? resolve_type(member) : TirType{});
        }
        return mint_tuple_type(members);
    }
    case ast::NodeKind::type_fn_ptr:
        resolved.kind = sema::TypeKind::fn_ptr;
        if (type_expr->element != nullptr) {
            // The fn type's element is its declared return type: indirect
            // calls type their result from it.
            TirType* element = arena->make<TirType>();
            if (element == nullptr) {
                arena_failed = true;
                resolved.kind = sema::TypeKind::error;
                return resolved;
            }
            *element = resolve_type(type_expr->element);
            resolved.element = element;
        }
        return resolved;
    case ast::NodeKind::type_unit:
        resolved.kind = sema::TypeKind::unit;
        return resolved;
    case ast::NodeKind::type_never:
        resolved.kind = sema::TypeKind::never;
        return resolved;
    default:
        resolved.kind = sema::TypeKind::error;
        return resolved;
    }
}

// CEP:WHAT: Returns the success discriminant of an enum (the first declared variant).
// CEP:WHY: The question operator and enum matches branch on the success variant, whose value must match the declaration order (Ok/Some first).
// CEP:STATUS: complete
// CEP:FAILURE: unknown enums return zero, which is the implicit first-variant value.
// CEP:ASSUMES: implicit discriminants count from zero in declaration order.
// CEP:COST: O(enums).
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp question-discriminant case.
// CEP:ID: TIR-162
auto TirBuilder::FunctionState::enum_success_discriminant(std::uint32_t enum_name_id) noexcept
    -> std::uint64_t {
    for (const EnumEntry& entry : enums) {
        if (entry.name_id == enum_name_id && !entry.variants.empty()) {
            return entry.variants.front().discriminant;
        }
    }
    return 0U;
}

// CEP:WHAT: Stores one branch result into the join cell, allocating the flagged cell on first store.
// CEP:WHY: Every predecessor edge of a value-producing join stores exactly once so emission can replace the merge load with a phi (k_flag_result_cell protocol).
// CEP:STATUS: complete
// CEP:FAILURE: terminated branches store nothing because their edge never reaches the merge; void branches leave the cell untouched.
// CEP:ASSUMES: all storing branches produce the same type (checked upstream).
// CEP:COST: one cell allocation per join plus one store per edge.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp join-cell cases.
// CEP:ID: TIR-163
auto TirBuilder::FunctionState::store_join_value(ExprResult& result, TirValue& cell, bool& has_cell,
                                                 TirType& cell_type, bool& has_type,
                                                 const core::SourceRange& range) noexcept -> void {
    if (result.is_void || result.terminated) {
        return;
    }
    if (!has_cell) {
        cell = emit_alloca(result.type, k_flag_result_cell);
        if (cell.id == 0U) {
            return;
        }
        has_cell = true;
        cell_type = result.type;
        has_type = true;
    }
    emit_store(cell, result.value, 0, k_flag_result_store);
    static_cast<void>(range);
}

// CEP:WHAT: Loads the join value at the merge block after all edge stores.
// CEP:WHY: The merge load of the flagged cell is the phi-defining instruction; void joins carry no value.
// CEP:STATUS: complete
// CEP:FAILURE: a missing cell yields a void result; emission keeps the alloca/store/load form rather than fabricating a phi.
// CEP:ASSUMES: called exactly once per join, with the merge block current.
// CEP:COST: one load.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp join-load cases.
// CEP:ID: TIR-164
auto TirBuilder::FunctionState::load_join_value(TirValue cell, bool has_cell,
                                                TirType cell_type) noexcept -> ExprResult {
    ExprResult result{};
    if (!has_cell || cell.id == 0U) {
        result.is_void = true;
        result.type = cell_type;
        return result;
    }
    result.value = emit_load(cell, cell_type, 0);
    result.type = cell_type;
    result.is_void = false;
    return result;
}

}  // namespace tether::ir
