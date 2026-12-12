# SEMA-307

Types a match expression: per-arm pattern shape, guards, uniform arm types, and exhaustiveness.

Source: `cold/sema/typecheck_pattern.cpp`.

## Tier 1: Beginner

Types a match expression: per-arm pattern shape, guards, uniform arm types, and exhaustiveness.

Matches must cover the scrutinee or carry a wildcard; arm values feed the enclosing context (TTH-016).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_pattern.cpp`. On failure it does the following,
without any silent fallback: emits match_not_exhaustive, match_unreachable_arm, type_mismatch, and effect diagnostics.

**Preconditions.** parser filled lhs=scrutinee and arms[i].pattern/.guard/.body.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(arms x pattern size).

**Failure paths.** emits match_not_exhaustive, match_unreachable_arm, type_mismatch, and effect diagnostics.

**Evidence.** match tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits match_not_exhaustive, match_unreachable_arm, type_mismatch, and effect diagnostics. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   parser filled lhs=scrutinee and arms[i].pattern/.guard/.body.

