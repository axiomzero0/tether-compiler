# SEMA-208

Rejects assignments that would require an implicit conversion or a nominal substitution.

Source: `cold/sema/typecheck_types.cpp`.

## Tier 1: Beginner

Rejects assignments that would require an implicit conversion or a nominal substitution.

Tether performs no implicit numeric conversion and no structural substitution between distinct nominals.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_types.cpp`. On failure it does the following,
without any silent fallback: emits type_implicit_conversion for numeric mismatches and type_mismatch otherwise.

**Preconditions.** null-pointer sources only flow into raw-pointer targets.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) plus equivalence walk.

**Failure paths.** emits type_implicit_conversion for numeric mismatches and type_mismatch otherwise.

**Evidence.** copy tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits type_implicit_conversion for numeric mismatches and type_mismatch otherwise. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   null-pointer sources only flow into raw-pointer targets.

