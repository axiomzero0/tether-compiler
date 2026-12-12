# SEMA-214

Verifies explicit generic call arguments against each parameter's declared trait bounds.

Source: `cold/sema/typecheck_decl.cpp`.

## Tier 1: Beginner

Verifies explicit generic call arguments against each parameter's declared trait bounds.

Unsatisfied bounds must fail at the call site even without monomorphization (TTH-003-OQ-009).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_decl.cpp`. On failure it does the following,
without any silent fallback: returns false when any bound lacks a matching impl; caller emits the diagnostic.

**Preconditions.** arguments are canonical; declaration tables are populated.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(params x bounds x impls).

**Failure paths.** returns false when any bound lacks a matching impl; caller emits the diagnostic.

**Evidence.** global value tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns false when any bound lacks a matching impl; caller emits the diagnostic. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   arguments are canonical; declaration tables are populated.

