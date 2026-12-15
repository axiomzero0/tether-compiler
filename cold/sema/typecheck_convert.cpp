// CEP:FILE: cold/sema/typecheck_convert.cpp
// CEP:WHAT: TTH-015 explicit conversion rules: the conversion-method vocabulary mapping and the per-kind source/target legality for from, try_from, trunc_into, wrap_into, saturate_into, and round_into.
// CEP:WHY: Conversion legality is method-specific and independent of canonicalization, so it splits out of typecheck_types.cpp (which keeps the type identity rules); one file keeps the conversion table reviewable.
// CEP:CLASS: CEP-1
// CEP:STATUS: complete
// CEP:FAILURE: none beyond the moved rules; emits type_mismatch for forbidden source/target combinations.
// CEP:ASSUMES: both operands are canonical scalar types; name ids come from the names.hpp conversion-method vocabulary.
// CEP:COST: O(1) per conversion check.
// CEP:EVIDENCE: unit tests tests/unit/sema/typecheck_test.cpp conversion cases.

#include "tether/sema/typecheck.hpp"
#include "tether/sema/typecheck_internal.hpp"

#include "tether/sema/names.hpp"

namespace tether::sema {



// CEP:WHAT: Maps a conversion method id to its TTH-015 conversion kind.
// CEP:WHY: Method dispatch needs one deterministic vocabulary mapping.
// CEP:STATUS: complete
// CEP:FAILURE: none; unknown ids map to none.
// CEP:ASSUMES: name ids come from the names.hpp conversion-method vocabulary.
// CEP:COST: O(1).
// CEP:EVIDENCE: conversion tests.
auto conversion_kind_for(std::uint32_t name_id) noexcept -> ConversionKind {
    switch (name_id) {
    case builtin::kMethodFrom: return ConversionKind::from;
    case builtin::kMethodTryFrom: return ConversionKind::try_from;
    case builtin::kMethodTruncInto: return ConversionKind::trunc_into;
    case builtin::kMethodWrapInto: return ConversionKind::wrap_into;
    case builtin::kMethodSaturateInto: return ConversionKind::saturate_into;
    case builtin::kMethodRoundInto: return ConversionKind::round_into;
    default: return ConversionKind::none;
    }
}

// CEP:WHAT: Applies the TTH-015 explicit conversion rules for one method call shape.
// CEP:WHY: from is lossless, try_from is fallible, trunc/wrap/saturate are narrowing, round is float-to-int.
// CEP:STATUS: complete
// CEP:FAILURE: emits type_mismatch for forbidden source/target combinations.
// CEP:ASSUMES: both operands are canonical scalar types.
// CEP:COST: O(1).
// CEP:EVIDENCE: conversion tests.
// CEP:ID: SEMA-202
auto check_conversion_method(TypeCheckState& state, ConversionKind kind, const Type* source,
                             const Type* target, const core::SourceRange& range) noexcept -> bool {
    if (source == nullptr || target == nullptr || source->kind == TypeKind::error
        || target->kind == TypeKind::error) {
        return true;
    }
    const auto width = [](const Type* type) { return static_cast<std::uint32_t>(bit_width(type->kind)); };
    const bool source_int = is_integer(source->kind);
    const bool target_int = is_integer(target->kind);
    const bool source_float = is_floating(source->kind);
    const bool target_float = is_floating(target->kind);
    bool ok = false;
    switch (kind) {
    case ConversionKind::from:
        ok = (source_int && target_int && width(target) > width(source)
              && is_signed_integer(source->kind) == is_signed_integer(target->kind))
            || (source_float && target_float && width(target) > width(source));
        break;
    case ConversionKind::try_from:
        ok = (source_int && target_int && !(source->kind == target->kind))
            || (source_float && target_float && width(target) < width(source));
        break;
    case ConversionKind::trunc_into:
    case ConversionKind::wrap_into:
        ok = source_int && target_int && width(target) <= width(source);
        break;
    case ConversionKind::saturate_into:
        ok = source_int && target_int;
        break;
    case ConversionKind::round_into:
        ok = source_float && target_int;
        break;
    default:
        ok = false;
        break;
    }
    if (!ok) {
        emit_diag(state, core::DiagId::type_mismatch, range);
    }
    return ok;
}

// CEP:WHAT: Reports whether an enum type is the two-variant unwrap shape used by `?` propagation.
// CEP:WHY: Result/Option spellings are user declarations, so `?` is typed structurally: one variant carries the unwrapped payload.
// CEP:STATUS: complete
// CEP:FAILURE: none; non-enums and wrong shapes report false.
// CEP:ASSUMES: the type was produced by canonical_type.
// CEP:COST: O(1) per variant pair.

} // namespace tether::sema
