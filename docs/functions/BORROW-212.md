# BORROW-212

Walks one match expression arm by arm in source order with the intersection merge.

Source: `cold/sema/borrow_walk.cpp`.

## Tier 1: Beginner

Walks one match expression arm by arm in source order with the intersection merge.

Match arms are branches; guards and bindings are walked as ordinary reads (TTH-004 section 11.2, TTH-016 section 7).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow_walk.cpp`. On failure it does the following,
without any silent fallback: none beyond the arm walks.

**Preconditions.** arms are MatchArm records produced by the parser; the scrutinee was already type-checked.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(arms x state size).

**Failure paths.** none beyond the arm walks.

**Evidence.** match binding cases of tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none beyond the arm walks. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   arms are MatchArm records produced by the parser; the scrutinee was already type-checked.

