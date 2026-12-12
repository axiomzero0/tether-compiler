# BORROW-100

Interns a place for a binding root and projection steps, deduplicating structurally.

Source: `cold/sema/borrow.cpp`.

## Tier 1: Beginner

Interns a place for a binding root and projection steps, deduplicating structurally.

Field-sensitive tracking needs one canonical record per accessed path; new sub-places inherit their parent state (TTH-004 section 9.2).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow.cpp`. On failure it does the following,
without any silent fallback: reports driver_capacity_exceeded once and returns kNoPlace beyond the place budget.

**Preconditions.** deeper projections than kMaxPlaceSteps reuse the truncated prefix conservatively.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(interned places) per lookup.

**Failure paths.** reports driver_capacity_exceeded once and returns kNoPlace beyond the place budget.

**Evidence.** field-sensitivity cases of tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** reports driver_capacity_exceeded once and returns kNoPlace beyond the place budget. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   deeper projections than kMaxPlaceSteps reuse the truncated prefix conservatively.

