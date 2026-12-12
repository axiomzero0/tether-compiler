# TEST-13

A payload-less enum variant match lowers to cmp_eq comparisons against the declared discriminants of the named variants.

Source: `tests/unit/ir/tir_cases.cpp`.

## Tier 1: Beginner

A payload-less enum variant match lowers to cmp_eq comparisons against the declared discriminants of the named variants.

Variant arms are the enum's decision surface (TTH-003 section 8.3); qualified Color::Red paths resolve to the variant name in the flat 0.1 space and compare the scrutinee against discriminant constants.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/ir/tir_cases.cpp`. On failure it does the following,
without any silent fallback: a failed assert aborts the binary before the case's pass line prints.

**Preconditions.** implicit discriminants count from zero in declaration order.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline pass over an enum and a three-arm match.

**Failure paths.** a failed assert aborts the binary before the case's pass line prints.

**Evidence.** the pass line "enum_variant_match_chain" printed by this program's main.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a failed assert aborts the binary before the case's pass line prints. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   implicit discriminants count from zero in declaration order.

