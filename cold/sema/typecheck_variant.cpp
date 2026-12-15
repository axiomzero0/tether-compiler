// CEP:FILE: cold/sema/typecheck_variant.cpp
// CEP:CLASS: CEP-1
// CEP:WHAT: Payload-variant construction typing: a qualified payload-variant name in call position types against the declared payload.
// CEP:WHY: Tagged-union construction is the payload enum's producing surface; this unit keeps the variant-table scan and argument typing next to the enum model it consumes.
// CEP:STATUS: complete
// CEP:FAILURE: arity mismatches emit type_mismatch; non-variant callees return null so the ordinary callee path proceeds.
// CEP:ASSUMES: the callee is a qualified path whose left segment names the enum; enum registration completed.
// CEP:COST: O(enums x variants) plus the argument checks.
// CEP:EVIDENCE: the payload-enum construction rows of tests/exec/hand/.

#include "tether/sema/typecheck_internal.hpp"

#include "tether/sema/names.hpp"

namespace tether::sema {

// CEP:WHAT: Types one payload-variant construction call (Enum::Variant(value)) against the declared payload.
// CEP:WHY: Tagged-union construction is the payload enum's producing surface (TTH-003 section 8.3): the callee text is a qualified variant name, the arguments type against the variant's declared payload types, and the result is the enum's nominal type.
// CEP:STATUS: complete
// CEP:FAILURE: arity mismatches emit type_mismatch; the argument check emits its own diagnostics; a non-variant callee returns null so the ordinary callee path proceeds.
// CEP:ASSUMES: the callee is a qualified path whose left segment names the enum; enum registration completed in phase one.
// CEP:COST: O(enums x variants) plus the argument checks.
// CEP:EVIDENCE: the payload-enum construction execution rows of tests/exec/hand/.
// CEP:ID: SEMA-316
[[nodiscard]] auto check_variant_construction(TypeCheckState& state, const ast::Expr& expr,
                                              const ast::Expr* callee) noexcept -> Type* {
    if (state.name_text_resolver == nullptr || callee == nullptr) {
        return nullptr;
    }
    std::string_view text{};
    if (!state.name_text_resolver(state.name_text_context, callee->name_id, &text)) {
        return nullptr;
    }
    constexpr std::size_t k_path_sep_len = 2U;
    const std::size_t separator = text.find("::");
    if (separator == std::string_view::npos) {
        return nullptr;
    }
    const std::string_view enum_text = text.substr(0U, separator);
    const std::string_view variant_text = text.substr(separator + k_path_sep_len);
    for (const EnumInfo& info : state.enums) {
        if (!state.name_text_resolver(state.name_text_context, info.name_id, &text)
            || text != enum_text) {
            continue;
        }
        check_visible(state, info.visibility, info.module_depth, expr.range);
        check_cross_file_access(state, info.file_id, info.visibility, expr.range);
        for (const EnumVariantInfo& variant : info.variants) {
            if (variant.payload_types.empty()
                || !state.name_text_resolver(state.name_text_context, variant.name_id, &text)
                || text != variant_text) {
                continue;
            }
            if (variant.payload_types.size() != expr.arg_count) {
                emit_diag(state, core::DiagId::type_mismatch, expr.range);
                return state.error_type;
            }
            for (std::uint32_t index = 0U; index < expr.arg_count; index += 1U) {
                const ast::Expr* argument =
                    expr.args != nullptr ? expr.args[index] : nullptr;
                if (argument == nullptr) {
                    emit_diag(state, core::DiagId::type_mismatch, expr.range);
                    return state.error_type;
                }
                Type* argument_type = check_expression(state, *argument, variant.payload_types[index]);
                check_assignable(state, variant.payload_types[index], argument_type,
                                 argument->range);
            }
            Type value{};
            value.kind = TypeKind::enum_;
            value.name_id = info.name_id;
            value.decl_index = kDeclTagEnum
                | static_cast<std::uint32_t>(&info - state.enums.data());
            return canonical_single(state, value);
        }
        // The enum matched but no payload variant did: not a construction.
        return nullptr;
    }
    return nullptr;
}


}  // namespace tether::sema
