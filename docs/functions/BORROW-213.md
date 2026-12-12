# BORROW-213

Walks one block with a scope frame and full scope-exit obligations.

Source: `cold/sema/borrow_walk.cpp`.

## Tier 1: Beginner

Walks one block with a scope frame and full scope-exit obligations.

Scope exits run deferred cleanup in reverse registration order and discharge destruction obligations (TTH-004 sections 10.1, 10.7).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow_walk.cpp`. On failure it does the following,
without any silent fallback: emits missing_destruction for unaccounted non-copy owned bindings.

**Preconditions.** block statements are arena-backed nodes with statement_count statements and an optional tail expression.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(statements x loans).

**Failure paths.** emits missing_destruction for unaccounted non-copy owned bindings.

**Evidence.** scope-exit and defer cases of tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits missing_destruction for unaccounted non-copy owned bindings. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   block statements are arena-backed nodes with statement_count statements and an optional tail expression.

