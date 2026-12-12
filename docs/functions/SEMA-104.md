# SEMA-104

Checks a let, const, or static local declaration for annotation, initialization, and transfer mode.

Source: `cold/sema/typecheck_pattern.cpp`.

## Tier 1: Beginner

Checks a let, const, or static local declaration for annotation, initialization, and transfer mode.

No-inference, unsized-local, and explicit-move rules all bind at the declaration site.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_pattern.cpp`. On failure it does the following,
without any silent fallback: emits type_no_inference, type_unsized_local, type_mismatch, and type_implicit_conversion.

**Preconditions.** the enclosing declaration's lifetime scope covers the annotation.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(initializer size).

**Failure paths.** emits type_no_inference, type_unsized_local, type_mismatch, and type_implicit_conversion.

**Evidence.** no-inference and conversion tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits type_no_inference, type_unsized_local, type_mismatch, and type_implicit_conversion. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the enclosing declaration's lifetime scope covers the annotation.

