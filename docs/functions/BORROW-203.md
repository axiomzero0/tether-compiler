# BORROW-203

Moves the value of one tracked place into its destination.

Source: `cold/sema/borrow_walk.cpp`.

## Tier 1: Beginner

Moves the value of one tracked place into its destination.

Affine ownership moves require initialization and no conflicting loans (TTH-004 sections 2.5, 3.2, 14.6).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow_walk.cpp`. On failure it does the following,
without any silent fallback: emits use_uninitialized, use_after_move, or move_of_borrowed; on success the source becomes Moved.

**Preconditions.** the move was written explicitly in source; the type checker rejected implicit transfers.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(loans).

**Failure paths.** emits use_uninitialized, use_after_move, or move_of_borrowed; on success the source becomes Moved.

**Evidence.** explicit-move and move-of-borrowed cases of tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits use_uninitialized, use_after_move, or move_of_borrowed; on success the source becomes Moved. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the move was written explicitly in source; the type checker rejected implicit transfers.

