// CEP:FILE: cold/ir/tir_build_values2.cpp
// CEP:CLASS: CEP-1
// CEP:WHAT: Synthesized-value lowering of the TIR builder: tuple layout minting, payload-enum aggregate layouts, dynamic-offset memory, function-pointer constants and indirect calls, and structural type equality.
// CEP:WHY: These units mint or emit the value shapes that have no source declaration (tuples, tagged enums, fn values); they share the FunctionState arena and struct table with tir_build.cpp and stay in one file so the synthesized-layout invariants live together.
// CEP:STATUS: complete
// CEP:FAILURE: arena exhaustion marks arena_failed and returns error shapes; callers surface the honest construct diagnostic.
// CEP:ASSUMES: the FunctionState tables (structs, enums, enum_layouts) were registered before use.
// CEP:COST: O(layouts) mint scans, O(1) emissions.
// CEP:EVIDENCE: the tuple, payload-enum, array, and fn-pointer execution rows of tests/exec/hand/.

#include "tether/ir/tir.hpp"
#include "tether/sema/names.hpp"

#include <vector>

namespace tether::ir {

constexpr std::uint64_t k_literal_base_shift_mask = 0xFFU;

constexpr std::uint32_t k_suffix_width_8 = 8U;

constexpr std::uint32_t k_suffix_width_16 = 16U;

constexpr std::uint32_t k_suffix_width_32 = 32U;

// CEP:WHAT: Resolves a literal kind field in the base|suffix<<8 encoding of sema::names.hpp.
// CEP:WHY: The parser convention for literal kinds is shared with sema::names.hpp; lowering must decode the same field sema types so every literal lands on one TIR type.
// CEP:STATUS: complete
// CEP:FAILURE: returns false when the base or suffix matches no convention; callers emit type_no_inference.
// CEP:ASSUMES: the literal base rides the low byte and the suffix id rides bits 8 and above.
// CEP:COST: O(1).
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp literal cases.
// CEP:ID: TIR-131
[[nodiscard]] auto decode_literal_kind(std::uint32_t literal_kind,
                                       sema::TypeKind* direct_kind) noexcept -> bool {
    // Every producer encodes literal kinds as base | suffix << 8 (parser and
    // programmatic builders alike); unsuffixed numerics stay context-typed.
    const std::uint32_t base = literal_kind & k_literal_base_shift_mask;
    const std::uint32_t suffix = sema::builtin::literal_suffix(literal_kind);
    switch (base) {
    case sema::builtin::kLiteralBaseTrue:
    case sema::builtin::kLiteralBaseFalse:
        *direct_kind = sema::TypeKind::bool_;
        return true;
    case sema::builtin::kLiteralBaseChar:
        *direct_kind = sema::TypeKind::char_;
        return true;
    case sema::builtin::kLiteralBaseInteger:
    case sema::builtin::kLiteralBaseFloat: {
        const auto suffix_kind = static_cast<lexer::LiteralSuffix>(suffix);
        if (suffix_kind == lexer::LiteralSuffix::none) {
            return false;
        }
        if (lexer::suffix_is_floating(suffix_kind)) {
            *direct_kind =
                suffix_kind == lexer::LiteralSuffix::f64 ? sema::TypeKind::f64 : sema::TypeKind::f32;
            return true;
        }
        const std::uint8_t width = lexer::suffix_bit_width(suffix_kind);
        const bool is_signed = lexer::suffix_is_signed(suffix_kind);
        switch (width) {
        case k_suffix_width_8:
            *direct_kind = is_signed ? sema::TypeKind::i8 : sema::TypeKind::u8;
            return true;
        case k_suffix_width_16:
            *direct_kind = is_signed ? sema::TypeKind::i16 : sema::TypeKind::u16;
            return true;
        case k_suffix_width_32:
            *direct_kind = is_signed ? sema::TypeKind::i32 : sema::TypeKind::u32;
            return true;
        default:
            *direct_kind = is_signed ? (suffix_kind == lexer::LiteralSuffix::isize
                                            ? sema::TypeKind::isize : sema::TypeKind::i64)
                                     : (suffix_kind == lexer::LiteralSuffix::usize
                                            ? sema::TypeKind::usize : sema::TypeKind::u64);
            return true;
        }
    }
    default:
        return false;
    }
}



// CEP:WHAT: Reinterprets a double's bits as u64 for a const_float instruction without violating strict aliasing.
// CEP:WHY: TIR stores float constants in the shared const_bits field; memcpy is the defined way to move the bit pattern.
// CEP:STATUS: complete
// CEP:FAILURE: none.
// CEP:ASSUMES: sizeof(double) >= sizeof(u64) on the host; only the first 8 bytes are copied.
// CEP:COST: O(1).
// CEP:EVIDENCE: tests/unit/codegen/codegen_test.cpp float constant case.
// CEP:ID: TIR-132
static auto memcpy_bits(std::uint64_t* out_bits, const double* value,
                        std::size_t bytes) noexcept -> void {
    __builtin_memcpy(out_bits, value, bytes < sizeof(double) ? bytes : sizeof(double));
}





// The i32 discriminant width of the tagged-enum layout.
constexpr std::uint32_t k_enum_discriminant_width = 4U;

// Synthetic closure name ids offset above the tuple base so minted
// functions and minted layouts stay in disjoint id ranges.
constexpr std::uint32_t k_closure_name_offset = 0x2000'0000U;

// Defined in tir_build_generic.cpp: structural TIR equality for instance dedupe.
[[nodiscard]] auto tir_types_equal(const TirType& left, const TirType& right) noexcept -> bool;

// CEP:WHAT: Mints (or finds) the positional struct entry for one tuple member list.
// CEP:WHY: Tuples are anonymous aggregates with no source name, but every aggregate path in the TIR (layout, field offsets, the place protocol, the aggregate ABI) already runs through the struct table, so a tuple mints a synthesized entry whose name id comes from k_tuple_name_base and whose field-name list stays empty — the marker that components are addressed by index, never by name. Identical member lists dedupe onto one entry so monomorphization and equality keep working.
// CEP:STATUS: complete
// CEP:FAILURE: arena exhaustion marks arena_failed and returns the error kind; mismatched re-mints cannot happen (dedupe precedes minting).
// CEP:ASSUMES: member types are fully resolved before minting; nested aggregate members were already minted.
// CEP:COST: O(entries x members) for the dedupe scan.
// CEP:EVIDENCE: the tuple execution rows of tests/exec/hand/.
// CEP:ID: TIR-193
[[nodiscard]] auto TirBuilder::FunctionState::mint_tuple_type(
    const std::vector<TirType>& members) noexcept -> TirType {
    for (const StructEntry& entry : structs) {
        if (!entry.field_name_ids.empty()
            || entry.field_types.size() != members.size()) {
            continue;
        }
        bool same = true;
        for (std::size_t index = 0; index < members.size(); index += 1) {
            same = same && tir_types_equal(entry.field_types[index], members[index]);
        }
        if (same) {
            TirType resolved{};
            resolved.kind = sema::TypeKind::struct_;
            resolved.name_id = entry.name_id;
            return resolved;
        }
    }
    StructEntry entry{};
    entry.name_id = k_tuple_name_base + static_cast<std::uint32_t>(structs.size());
    std::uint64_t offset = 0U;
    for (const TirType& member : members) {
        const std::uint32_t align = tir_type_align(member, structs, 0U);
        entry.alignment = entry.alignment < align ? align : entry.alignment;
        offset = (offset + align - 1U) / align * align;
        entry.field_offsets.push_back(static_cast<std::uint32_t>(offset));
        offset += tir_type_size(member, structs, 0U);
        entry.field_types.push_back(member);
    }
    if (entry.alignment > 1U) {
        offset = (offset + entry.alignment - 1U) / entry.alignment * entry.alignment;
    }
    entry.size_bytes = offset;
    structs.push_back(entry);
    TirType resolved{};
    resolved.kind = sema::TypeKind::struct_;
    resolved.name_id = entry.name_id;
    return resolved;
}



// CEP:WHAT: Mints (or finds) the tagged aggregate layout for one payload-carrying enum.
// CEP:WHY: Payload enums are tagged unions: a struct entry {discriminant: i32, payload region: [N x i8]} with the region sized to the largest payload and aligned to the largest payload alignment. Payload-less enums stay scalar, so every existing enum surface is unchanged; the minted entry carries the standard place protocol and the module table publishes it like every other synthesized layout.
// CEP:STATUS: complete
// CEP:FAILURE: unknown enums or allocation failure return the error kind (arena_failed set on the latter).
// CEP:ASSUMES: enum registration completed; payload types were resolved at collect time.
// CEP:COST: O(layouts) for the lookup scan.
// CEP:EVIDENCE: the payload-enum execution rows of tests/exec/hand/.
// CEP:ID: TIR-200
[[nodiscard]] auto TirBuilder::FunctionState::enum_aggregate_type(std::uint32_t enum_name_id) noexcept
    -> TirType {
    for (const EnumLayout& layout : enum_layouts) {
        if (layout.enum_name_id == enum_name_id) {
            TirType resolved{};
            resolved.kind = sema::TypeKind::struct_;
            resolved.name_id = layout.struct_name_id;
            return resolved;
        }
    }
    const EnumEntry* entry = nullptr;
    for (const EnumEntry& candidate : enums) {
        if (candidate.name_id == enum_name_id) {
            entry = &candidate;
            break;
        }
    }
    if (entry == nullptr) {
        TirType error{};
        error.kind = sema::TypeKind::error;
        return error;
    }
    std::uint64_t payload_size = 0U;
    std::uint32_t payload_align = k_enum_discriminant_width;
    std::vector<std::vector<std::uint32_t>> variant_offsets(entry->variants.size());
    for (std::size_t slot = 0; slot < entry->variants.size(); ++slot) {
        const EnumVariantEntry& variant = entry->variants[slot];
        if (!variant.has_payload) {
            continue;
        }
        // Each variant's payloads pack sequentially at aligned offsets
        // within the region; the region sizes to the widest variant.
        std::uint64_t cursor = 0U;
        for (const TirType& payload : variant.payload_types) {
            const std::uint32_t align = tir_type_align(payload, structs, 0U);
            const std::uint64_t size = tir_type_size(payload, structs, 0U);
            payload_align = payload_align < align ? align : payload_align;
            cursor = (cursor + align - 1U) / align * align;
            variant_offsets[slot].push_back(static_cast<std::uint32_t>(cursor));
            cursor += size;
        }
        payload_size = payload_size < cursor ? cursor : payload_size;
    }
    const std::uint64_t payload_offset =
        (k_enum_discriminant_width + payload_align - 1U) / payload_align * payload_align;
    const std::uint64_t total =
        (payload_offset + payload_size + payload_align - 1U) / payload_align * payload_align;
    StructEntry aggregate{};
    aggregate.name_id = k_tuple_name_base + static_cast<std::uint32_t>(structs.size());
    aggregate.alignment = payload_align < k_enum_discriminant_width
            ? k_enum_discriminant_width : payload_align;
    aggregate.size_bytes = total;
    aggregate.field_offsets.push_back(0U);
    aggregate.field_types.push_back(TirType{});
    aggregate.field_types.back().kind = sema::TypeKind::i32;
    aggregate.field_offsets.push_back(static_cast<std::uint32_t>(payload_offset));
    aggregate.field_types.push_back(TirType{});
    aggregate.field_types.back().kind = sema::TypeKind::array;
    TirType* region_element = arena->make<TirType>();
    if (region_element == nullptr) {
        arena_failed = true;
        TirType error{};
        error.kind = sema::TypeKind::error;
        return error;
    }
    region_element->kind = sema::TypeKind::i8;
    aggregate.field_types.back().element = region_element;
    aggregate.field_types.back().array_length = payload_size;
    structs.push_back(aggregate);
    EnumLayout layout{};
    layout.enum_name_id = enum_name_id;
    layout.struct_name_id = aggregate.name_id;
    layout.payload_offset = payload_offset;
    layout.variant_payload_offsets = std::move(variant_offsets);
    enum_layouts.push_back(layout);
    TirType resolved{};
    resolved.kind = sema::TypeKind::struct_;
    resolved.name_id = aggregate.name_id;
    return resolved;
}



// CEP:WHAT: Returns the enum layout whose minted struct entry carries this name id.
// CEP:WHY: Match lowering recognizes aggregate scrutinees as payload enums through the layout table, keeping the scalar enum path untouched.
// CEP:STATUS: complete
// CEP:FAILURE: returns null for non-enum aggregates.
// CEP:ASSUMES: none.
// CEP:COST: O(layouts).
// CEP:EVIDENCE: the payload-enum match rows of tests/exec/hand/.
// CEP:ID: TIR-201
[[nodiscard]] auto TirBuilder::FunctionState::enum_layout_of(std::uint32_t struct_name_id) const noexcept
    -> const EnumLayout* {
    for (const EnumLayout& layout : enum_layouts) {
        if (layout.struct_name_id == struct_name_id) {
            return &layout;
        }
    }
    return nullptr;
}



// CEP:WHAT: Emits a function-pointer constant naming one module function.
// CEP:WHY: Function values (a named fn bound to a fn-pointer type, the minted anonymous function of a closure literal) reference the function by module slot, and emission resolves the slot to the LLVM function value — a Function IS a pointer value (TTH-002 function types).
// CEP:STATUS: complete
// CEP:FAILURE: arena failure returns the null value.
// CEP:ASSUMES: the module index names a function the module table will carry.
// CEP:COST: one arena allocation.
// CEP:EVIDENCE: the fn-pointer execution rows of tests/exec/hand/.
// CEP:ID: TIR-204
[[nodiscard]] auto TirBuilder::FunctionState::emit_const_fn_ptr(std::uint32_t module_index,
                                                                TirType fn_type) noexcept
    -> TirValue {
    TirInstruction* instruction = make_instr();
    if (instruction == nullptr) {
        return TirValue{};
    }
    instruction->opcode = TirOpcode::const_fn_ptr;
    instruction->result = fresh_value(fn_type);
    instruction->const_bits = module_index;
    append(instruction);
    return instruction->result;
}



// CEP:WHAT: Emits one indirect call through a function-pointer value.
// CEP:WHY: Calls through fn-pointer bindings and closures lower onto the call_indirect opcode: the callee value rides lhs, the operands ride args, and emission builds the LLVM function type from the live operand types (TTH-002 function types).
// CEP:STATUS: complete
// CEP:FAILURE: arena failure returns the null value.
// CEP:ASSUMES: the callee value is a function pointer; the result type names the callee's return.
// CEP:COST: one arena allocation plus the operand array.
// CEP:EVIDENCE: the indirect-call execution rows of tests/exec/hand/.
// CEP:ID: TIR-205
[[nodiscard]] auto TirBuilder::FunctionState::emit_call_indirect_value(
    TirValue callee, const TirValue* args, std::uint32_t arg_count,
    const TirType& result_type) noexcept -> TirValue {
    TirInstruction* instruction = make_instr();
    if (instruction == nullptr) {
        return TirValue{};
    }
    instruction->opcode = TirOpcode::call_indirect;
    instruction->result = fresh_value(result_type);
    instruction->lhs = callee;
    instruction->arg_count = arg_count;
    if (arg_count != 0U && args != nullptr) {
        instruction->args = static_cast<TirValue*>(
            arena->allocate(sizeof(TirValue) * arg_count, alignof(TirValue)));
        if (instruction->args == nullptr) {
            arena_failed = true;
            return TirValue{};
        }
        for (std::uint32_t index = 0U; index < arg_count; index += 1U) {
            instruction->args[index] = args[index];
        }
    }
    append(instruction);
    return instruction->result;
}



// CEP:WHAT: Emits a load whose byte offset is a runtime value (array indexing).
// CEP:WHY: The const offset protocol covers fixed layouts; indexed access multiplies the index by the element stride and loads through that dynamic address, with the bounds trap branched BEFORE this load (the trap-first protocol).
// CEP:STATUS: complete
// CEP:FAILURE: arena failure returns the null value.
// CEP:ASSUMES: the offset value is an integer byte count within the pointed-to aggregate; the bounds check already ran.
// CEP:COST: one arena allocation.
// CEP:EVIDENCE: the array-index execution rows of tests/exec/hand/.
// CEP:ID: TIR-195
[[nodiscard]] auto TirBuilder::FunctionState::emit_load_dynamic(TirValue pointer,
                                                                TirType loaded_type,
                                                                TirValue byte_offset) noexcept
    -> TirValue {
    TirInstruction* instruction = make_instr();
    if (instruction == nullptr) {
        return TirValue{};
    }
    instruction->opcode = TirOpcode::load;
    instruction->result = fresh_value(loaded_type);
    instruction->lhs = pointer;
    instruction->aux = byte_offset;
    append(instruction);
    return instruction->result;
}



// CEP:WHAT: Emits a store whose byte offset is a runtime value (array-index assignment).
// CEP:WHY: The dynamic-offset store is the assignment counterpart of the dynamic load: the index stride lands in aux, the bounds trap branched before it.
// CEP:STATUS: complete
// CEP:FAILURE: arena failure emits nothing.
// CEP:ASSUMES: same as emit_load_dynamic.
// CEP:COST: one arena allocation.
// CEP:EVIDENCE: the array-index assignment rows of tests/exec/hand/.
// CEP:ID: TIR-196
auto TirBuilder::FunctionState::emit_store_dynamic(TirValue pointer, TirValue value,
                                                   TirValue byte_offset,
                                                   std::uint32_t flags) noexcept -> void {
    TirInstruction* instruction = make_instr();
    if (instruction == nullptr) {
        return;
    }
    instruction->opcode = TirOpcode::store;
    instruction->lhs = pointer;
    instruction->rhs = value;
    instruction->aux = byte_offset;
    instruction->flags = flags;
    append(instruction);
}


// CEP:WHAT: Lowers one indirect call through a fn-pointer binding.
// CEP:WHY: The callee value loads from the binding (cell-backed or direct), the arguments materialize through the place protocol, and the result type is the fn type's declared return (TTH-002 function types).
// CEP:STATUS: complete
// CEP:FAILURE: argument lowering failure returns the error result through its own diagnostic.
// CEP:ASSUMES: sema checked the argument count and types against the fn type's signature.
// CEP:COST: one load plus the argument walk and one call instruction.
// CEP:EVIDENCE: the fn-pointer execution rows of tests/exec/hand/.
// CEP:ID: TIR-206
[[nodiscard]] auto TirBuilder::FunctionState::lower_indirect_call(const ast::Expr& expr,
                                                                  const Binding& fn_binding) noexcept
    -> ExprResult {
    const TirValue callee = fn_binding.direct
        ? fn_binding.value
        : emit_load(fn_binding.value, fn_binding.type, 0U);
    if (callee.id == 0U) {
        return lower_unsupported(expr);
    }
    TirValue* args = expr.arg_count == 0U
                         ? nullptr
                         : static_cast<TirValue*>(arena->allocate(
                               sizeof(TirValue) * expr.arg_count, alignof(TirValue)));
    if (expr.arg_count != 0U && args == nullptr) {
        arena_failed = true;
        ExprResult error{};
        error.type.kind = sema::TypeKind::error;
        return error;
    }
    for (std::uint32_t index = 0U; index < expr.arg_count; index += 1U) {
        const ast::Expr* argument = expr.args != nullptr ? expr.args[index] : nullptr;
        if (argument == nullptr) {
            return lower_unsupported(expr);
        }
        const ExprResult value = lower_expr_at(*argument, TirType{});
        if (value.is_void || value.value.id == 0U) {
            return lower_unsupported(expr);
        }
        const TirValue materialized = materialize_value(value);
        if (materialized.id == 0U) {
            return lower_unsupported(expr);
        }
        args[index] = materialized;
    }
    TirType result_type{};
    result_type.kind = sema::TypeKind::unit;
    if (fn_binding.type.element != nullptr) {
        result_type = *fn_binding.type.element;
    }
    ExprResult result{};
    result.type = result_type;
    result.is_void = result_type.kind == sema::TypeKind::unit;
    result.value = emit_call_indirect_value(callee, args, expr.arg_count, result_type);
    return result;
}



// CEP:WHAT: Lowers one non-capturing closure literal (|| body) into the anonymous function it names and a const_fn_ptr value to it.
// CEP:WHY: The 0.1 closure grammar puts only captures between the pipes (their types are discarded at parse), so the non-capturing form is a zero-parameter function literal: the minted entry carries the body and an optional declared return, the worklist drains it like an instance minted during body lowering, and the site's value is the function-pointer constant (TTH-002 13.12). Capturing closures gate honestly: a captured environment would need an env-carrying value shape 0.1 does not define.
// CEP:STATUS: complete
// CEP:FAILURE: capturing closures, non-binding parameter patterns, and body failures emit lower_unsupported_construct.
// CEP:ASSUMES: sema typed the literal against the expected fn-pointer type and checked captures.
// CEP:COST: one entry mint plus the deferred body lowering.
// CEP:EVIDENCE: the closure execution rows of tests/exec/hand/.
// CEP:ID: TIR-207
[[nodiscard]] auto TirBuilder::FunctionState::lower_closure(const ast::Expr& expr) noexcept
    -> ExprResult {
    // The 0.1 closure grammar: `|captures| -> Ret body` — captures carry
    // no parameter role (their types are discarded at parse), so the
    // non-capturing form `|| body` is a zero-parameter function literal
    // and anything with captures needs an env-carrying value shape 0.1
    // does not define (honest gate).
    if (expr.capture_count != 0U) {
        return lower_unsupported(expr);
    }
    const ast::Block* body = nullptr;
    if (expr.body != nullptr) {
        body = static_cast<const ast::Block*>(expr.body);
    } else if (expr.rhs != nullptr) {
        // Expression-bodied closures wrap their expression in a synthetic
        // block so the anonymous function lowers through the ordinary
        // block-value path (tail expressions produce the result).
        ast::Block* wrapper = arena->make<ast::Block>();
        if (wrapper == nullptr) {
            arena_failed = true;
            return lower_unsupported(expr);
        }
        wrapper->statements = nullptr;
        wrapper->statement_count = 0U;
        wrapper->tail_expr = expr.rhs;
        body = wrapper;
    }
    if (body == nullptr) {
        return lower_unsupported(expr);
    }
    FunctionEntry entry{};
    entry.name_id = k_tuple_name_base + k_closure_name_offset
        + static_cast<std::uint32_t>(functions.size());
    entry.is_closure = true;
    entry.closure_body = body;
    entry.closure_param_name = 0U;
    entry.closure_param_type.kind = sema::TypeKind::error;
    if (expr.as_type != nullptr) {
        // The arrow type is the closure's declared RETURN; without it the
        // body's own type names the result (expression inference).
        entry.closure_param_type = resolve_type(expr.as_type);
    }
    entry.index = static_cast<std::uint32_t>(functions.size());
    // Closure mints reserve module slots exactly like generic instances:
    // the module function array is sized for declared functions plus the
    // reservation counter, so every mint (instance or closure) must bump
    // it or the slot write runs past the array's end.
    instantiations += 1U;
    entry.module_index = static_cast<std::int32_t>(next_module_index);
    next_module_index += 1U;
    functions.push_back(entry);
    lowering_queue.push_back(entry.index);
    TirType fn_type{};
    fn_type.kind = sema::TypeKind::fn_ptr;
    const TirValue value = emit_const_fn_ptr(
        static_cast<std::uint32_t>(entry.module_index), fn_type);
    ExprResult result{};
    result.type = fn_type;
    result.value = value;
    result.is_void = false;
    return result;
}



// CEP:WHAT: Lowers one payload-variant construction (Enum::Variant(value)) into a fresh tagged cell.
// CEP:WHY: Construction is one alloca of the enum's aggregate layout, one i32 store of the declared discriminant at offset zero, and one payload store into the region at the layout's payload offset — the argument materializes through the place protocol, and the produced cell slots into every aggregate boundary (TTH-003 tagged unions).
// CEP:STATUS: complete
// CEP:FAILURE: a non-variant callee, an arity mismatch, or a payload failure returns the void result so the caller falls through to intrinsic lowering; those sites emit their own diagnostics.
// CEP:ASSUMES: the callee text is a qualified variant name whose left segment names a registered enum; the typechecker typed the argument against the declared payload.
// CEP:COST: one alloca plus two stores.
// CEP:EVIDENCE: the payload-enum construction execution rows of tests/exec/hand/.
// CEP:ID: TIR-202
[[nodiscard]] auto TirBuilder::FunctionState::lower_variant_construction(const ast::Expr& expr) noexcept
    -> ExprResult {
    if (expr.callee == nullptr) {
        return ExprResult{};
    }
    const std::string_view text = resolve_text(expr.callee->name_id);
    constexpr std::size_t k_path_sep_len = 2U;
    const std::size_t separator = text.find("::");
    if (separator == std::string_view::npos) {
        return ExprResult{};
    }
    const std::string_view enum_text = text.substr(0U, separator);
    const std::string_view variant_text = text.substr(separator + k_path_sep_len);
    std::string_view other{};
    const EnumEntry* enum_entry = nullptr;
    for (const EnumEntry& candidate : enums) {
        if (resolver(resolver_context, candidate.name_id, &other) && other == enum_text) {
            enum_entry = &candidate;
            break;
        }
    }
    if (enum_entry == nullptr) {
        return ExprResult{};
    }
    for (std::size_t variant_slot = 0; variant_slot < enum_entry->variants.size();
         ++variant_slot) {
        const EnumVariantEntry& variant = enum_entry->variants[variant_slot];
        if (!resolver(resolver_context, variant.name_id, &other) || other != variant_text) {
            continue;
        }
        if (!variant.has_payload || expr.arg_count != variant.payload_types.size()
            || expr.args == nullptr) {
            return ExprResult{};
        }
        const TirType aggregate = enum_aggregate_type(enum_entry->name_id);
        if (aggregate.kind != sema::TypeKind::struct_) {
            return ExprResult{};
        }
        const EnumLayout* layout = enum_layout_of(aggregate.name_id);
        if (layout == nullptr) {
            return ExprResult{};
        }
        const TirValue cell = emit_alloca(aggregate, 0U);
        TirType discriminant_type{};
        discriminant_type.kind = sema::TypeKind::i32;
        const TirValue discriminant = emit_const_int(variant.discriminant, discriminant_type);
        emit_store(cell, discriminant, 0U, 0U);
        for (std::uint32_t slot = 0U; slot < expr.arg_count; ++slot) {
            const ast::Expr* argument = expr.args[slot];
            if (argument == nullptr) {
                return ExprResult{};
            }
            const ExprResult value = lower_expr_at(*argument, variant.payload_types[slot]);
            if (value.is_void || value.value.id == 0U) {
                return ExprResult{};
            }
            const TirValue stored = materialize_value(value);
            if (stored.id == 0U) {
                return ExprResult{};
            }
            emit_store(cell, stored,
                       layout->payload_offset
                           + layout->variant_payload_offsets[variant_slot][slot], 0U);
        }
        ExprResult result{};
        result.type = aggregate;
        result.value = cell;
        result.is_void = false;
        result.is_place = true;
        return result;
    }
    return ExprResult{};
}


// CEP:WHAT: Lowers a tuple literal into a fresh cell with one store per member at its positional offset.
// CEP:WHY: Tuples are anonymous aggregates under the place protocol: the expected type (or the member expressions) mint the positional struct entry, construction is one alloca plus one aligned offset store per member, and the produced cell slots into the binding and boundary machinery every aggregate already uses (TTH-003 aggregates).
// CEP:STATUS: complete
// CEP:FAILURE: member lowering failure or an arity mismatch against the expected layout emits lower_unsupported_construct.
// CEP:ASSUMES: sema checked member types against the expected tuple; the parser packs members into args.
// CEP:COST: one alloca plus O(members) stores.
// CEP:EVIDENCE: the tuple execution rows of tests/exec/hand/.
// CEP:ID: TIR-197
[[nodiscard]] auto TirBuilder::FunctionState::lower_tuple_literal(const ast::Expr& expr,
                                                                  const TirType& expected) noexcept
    -> ExprResult {
    const StructEntry* layout = nullptr;
    if (expected.kind == sema::TypeKind::struct_) {
        layout = find_struct(structs, expected.name_id);
    }
    if (layout != nullptr
        && layout->field_types.size() != expr.arg_count) {
        layout = nullptr;
    }
    if (layout == nullptr) {
        // No usable expected layout: mint one from the member expressions.
        std::vector<TirType> members{};
        for (std::uint32_t index = 0U; index < expr.arg_count; index += 1U) {
            const ast::Expr* member = expr.args != nullptr ? expr.args[index] : nullptr;
            if (member == nullptr) {
                return lower_unsupported(expr);
            }
            const ExprResult value = lower_expr_at(*member, TirType{});
            if (value.is_void || value.value.id == 0U) {
                return lower_unsupported(expr);
            }
            members.push_back(value.type);
            // Lowering happened for the type only; the store pass below
            // re-lowers each member against the minted layout.
        }
        const TirType minted = mint_tuple_type(members);
        layout = find_struct(structs, minted.name_id);
        if (layout == nullptr) {
            return lower_unsupported(expr);
        }
    }
    TirType tuple_type{};
    tuple_type.kind = sema::TypeKind::struct_;
    tuple_type.name_id = layout->name_id;
    const TirValue cell = emit_alloca(tuple_type, 0U);
    for (std::uint32_t index = 0U; index < expr.arg_count; index += 1U) {
        const ast::Expr* member = expr.args != nullptr ? expr.args[index] : nullptr;
        if (member == nullptr) {
            return lower_unsupported(expr);
        }
        const ExprResult value = lower_expr_at(*member, layout->field_types[index]);
        if (value.is_void || value.value.id == 0U) {
            return lower_unsupported(expr);
        }
        const TirValue stored = materialize_value(value);
        if (stored.id == 0U) {
            return lower_unsupported(expr);
        }
        emit_store(cell, stored, static_cast<std::uint64_t>(
                     layout->field_offsets[index]), 0U);
    }
    ExprResult result{};
    result.type = tuple_type;
    result.value = cell;
    result.is_void = false;
    result.is_place = true;
    return result;
}



// CEP:WHAT: Lowers an array literal into a fresh cell with one store per element at its index stride.
// CEP:WHY: Arrays carry element and length on the type: construction is one alloca of the array type plus one store per element at index times the element stride, and the produced cell follows the aggregate place protocol (TTH-003 aggregates).
// CEP:STATUS: complete
// CEP:FAILURE: a missing expected array type, element lowering failure, or an arity mismatch emits lower_unsupported_construct.
// CEP:ASSUMES: sema checked the literal length against the declared length; the parser packs elements into args.
// CEP:COST: one alloca plus O(elements) stores.
// CEP:EVIDENCE: the array execution rows of tests/exec/hand/.
// CEP:ID: TIR-198
[[nodiscard]] auto TirBuilder::FunctionState::lower_array_literal(const ast::Expr& expr,
                                                                  const TirType& expected) noexcept
    -> ExprResult {
    TirType array_type{};
    if (expected.kind == sema::TypeKind::array && expected.element != nullptr) {
        array_type = expected;
    } else {
        // No usable expected type: infer from the first element.
        if (expr.args == nullptr || expr.arg_count == 0U || expr.args[0] == nullptr) {
            return lower_unsupported(expr);
        }
        const ExprResult first = lower_expr_at(*expr.args[0], TirType{});
        if (first.is_void || first.value.id == 0U) {
            return lower_unsupported(expr);
        }
        TirType* element = arena->make<TirType>();
        if (element == nullptr) {
            arena_failed = true;
            return lower_unsupported(expr);
        }
        *element = first.type;
        array_type.kind = sema::TypeKind::array;
        array_type.element = element;
        array_type.array_length = expr.arg_count;
    }
    if (array_type.array_length != expr.arg_count) {
        fail(core::DiagId::type_mismatch, expr.range);
        ExprResult error{};
        error.type.kind = sema::TypeKind::error;
        return error;
    }
    const std::uint64_t stride = tir_type_size(*array_type.element, structs, 0U);
    const TirValue cell = emit_alloca(array_type, 0U);
    for (std::uint32_t index = 0U; index < expr.arg_count; index += 1U) {
        const ast::Expr* element_expr = expr.args != nullptr ? expr.args[index] : nullptr;
        if (element_expr == nullptr) {
            return lower_unsupported(expr);
        }
        const ExprResult value = lower_expr_at(*element_expr, *array_type.element);
        if (value.is_void || value.value.id == 0U) {
            return lower_unsupported(expr);
        }
        const TirValue stored = materialize_value(value);
        if (stored.id == 0U) {
            return lower_unsupported(expr);
        }
        emit_store(cell, stored, static_cast<std::uint64_t>(index) * stride, 0U);
    }
    ExprResult result{};
    result.type = array_type;
    result.value = cell;
    result.is_void = false;
    result.is_place = true;
    return result;
}



// CEP:WHAT: Lowers base[index] for tuple components (constant position, fixed offset) and array elements (runtime index, stride-scaled dynamic offset behind a trap-first bounds check).
// CEP:WHY: Tuples address components by index position, which the typechecker pins to a constant, so the load is the ordinary fixed-offset protocol; arrays scale the runtime index by the element stride and must bound it FIRST — an out-of-range index panics with reason 4 before the scaled offset can point outside the aggregate (the trap-first protocol, like checked div).
// CEP:STATUS: complete
// CEP:FAILURE: non-place bases (call results), non-constant tuple positions, and out-of-range positions emit lower_unsupported_construct.
// CEP:ASSUMES: sema typed the base as a tuple or array and the index as an integer; the base lowers to a cell through the place protocol.
// CEP:COST: one comparison and branch (arrays) plus one load; one multiply for arrays.
// CEP:EVIDENCE: the tuple-index and array-index execution rows of tests/exec/hand/.
// CEP:ID: TIR-199
[[nodiscard]] auto TirBuilder::FunctionState::lower_index(const ast::Expr& expr) noexcept
    -> ExprResult {
    if (expr.lhs == nullptr || expr.rhs == nullptr) {
        return lower_unsupported(expr);
    }
    const ExprResult base = lower_expr_at(*expr.lhs, TirType{});
    if (base.is_void || base.value.id == 0U) {
        return lower_unsupported(expr);
    }
    TirValue base_cell = base.value;
    if (!base.is_place) {
        // A value base (an aggregate call result) materializes into a
        // fresh cell first: indexing offsets from a place, and the temp
        // cell owns the value for the load's lifetime.
        if (!is_aggregate_kind(base.type.kind)) {
            return lower_unsupported(expr);
        }
        base_cell = emit_alloca(base.type, 0U);
        emit_store(base_cell, base.value, 0U, 0U);
    }
    const StructEntry* layout = base.type.kind == sema::TypeKind::struct_
        ? find_struct(structs, base.type.name_id) : nullptr;
    if (layout != nullptr && layout->field_name_ids.empty()) {
        // Tuple component access: the position is a source constant.
        if (expr.rhs->kind != ast::NodeKind::expr_literal
            || sema::builtin::literal_base(expr.rhs->literal_kind)
                   != sema::builtin::kLiteralBaseInteger
            || expr.rhs->integer_value >= layout->field_types.size()) {
            return lower_unsupported(expr);
        }
        const std::uint32_t position =
            static_cast<std::uint32_t>(expr.rhs->integer_value);
        ExprResult result{};
        result.type = layout->field_types[position];
        result.is_void = false;
        result.value = emit_load(base_cell, result.type,
                                 static_cast<std::uint64_t>(
                                     layout->field_offsets[position]));
        return result;
    }
    if (base.type.kind == sema::TypeKind::array && base.type.element != nullptr) {
        // Array element access: trap-first bounds check, then a
        // stride-scaled dynamic load.
        const ExprResult index = lower_expr_at(*expr.rhs, TirType{});
        if (index.is_void || index.value.id == 0U) {
            return lower_unsupported(expr);
        }
        const TirValue bound = emit_const_int(base.type.array_length, index.type);
        const TirValue excess = emit_binary(TirOpcode::cmp_ge, index.value, bound,
                                            bool_type());
        if (excess.id == 0U) {
            return lower_unsupported(expr);
        }
        const std::uint32_t panic_block = panic_block_for(k_panic_index_out_of_bounds);
        const std::uint32_t ok_block = new_block();
        emit_cond_branch(excess, panic_block, ok_block);
        switch_to(ok_block);
        const std::uint64_t stride = tir_type_size(*base.type.element, structs, 0U);
        const TirValue stride_value = emit_const_int(stride, index.type);
        const TirValue offset = emit_binary(TirOpcode::wrapping_mul, index.value,
                                            stride_value, index.type);
        if (offset.id == 0U) {
            return lower_unsupported(expr);
        }
        ExprResult result{};
        result.type = *base.type.element;
        result.is_void = false;
        result.value = emit_load_dynamic(base_cell, result.type, offset);
        return result;
    }
    return lower_unsupported(expr);
}


// CEP:WHAT: Lowers a scalar literal to its constant instruction, honoring both literal-kind encodings.
// CEP:WHY: Integer, float, bool, and char constants feed every arithmetic and comparison test; the encoding must not change the emitted constant.
// CEP:STATUS: complete
// CEP:FAILURE: kind matching no convention emits type_no_inference and returns kind error.
// CEP:ASSUMES: integer values ride integer_value, floats ride float_value, chars ride char_value.
// CEP:COST: O(1) instructions.
// CEP:EVIDENCE: tests/unit/ir/tir_test.cpp literal and arithmetic cases.
// CEP:ID: TIR-134
[[nodiscard]] auto TirBuilder::FunctionState::lower_literal(const ast::Expr& expr,
                                                            const TirType& expected) noexcept
    -> ExprResult {
    ExprResult result{};
    sema::TypeKind kind = sema::TypeKind::unit;
    bool kind_known = false;
    if (!decode_literal_kind(expr.literal_kind, &kind)) {
        if (expr.literal_kind == 0U && expected.kind != sema::TypeKind::unit) {
            kind = expected.kind;
            kind_known = true;
        }
    } else {
        kind_known = kind_is_scalar(kind);
    }
    if (!kind_known) {
        fail(core::DiagId::type_no_inference, expr.range);
        result.type.kind = sema::TypeKind::error;
        return result;
    }
    TirType type{};
    type.kind = kind;
    result.type = type;
    result.is_void = false;
    if (kind == sema::TypeKind::bool_) {
        result.value = emit_const_bool(
            sema::builtin::literal_base(expr.literal_kind) == sema::builtin::kLiteralBaseTrue);
    } else if (kind == sema::TypeKind::f32 || kind == sema::TypeKind::f64) {
        TirInstruction* instruction = make_instr();
        if (instruction != nullptr) {
            instruction->opcode = TirOpcode::const_float;
            instruction->result = fresh_value(type);
            const double float_value = expr.float_value;
            std::uint64_t bits = 0;
            memcpy_bits(&bits, &float_value, sizeof(bits));
            instruction->const_bits = bits;
            append(instruction);
            result.value = instruction->result;
        }
    } else if (kind == sema::TypeKind::char_) {
        result.value = emit_const_int(expr.char_value, type);
    } else {
        result.value = emit_const_int(expr.integer_value, type);
    }
    return result;
}


}  // namespace tether::ir
