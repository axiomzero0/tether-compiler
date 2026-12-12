# TEST-18

Binding the same name twice is rejected as shadowing.

Source: `tests/unit/sema/borrow_cases.cpp`.

## Tier 1: Beginner

Binding the same name twice is rejected as shadowing.

name binding belongs to the type checker, so shadowing is rejected before borrowing.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/borrow_cases.cpp`. On failure it does the following,
without any silent fallback: a failed assert in expect_type_reject aborts the binary (-UNDEBUG).

**Preconditions.** the fixture is well-formed apart from the duplicate binding of the same name.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one type-check pass over a small fixture.

**Failure paths.** a failed assert in expect_type_reject aborts the binary (-UNDEBUG).

**Evidence.** the shadowing assert of expect_type_reject; listed in the case table.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a failed assert in expect_type_reject aborts the binary (-UNDEBUG). There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the fixture is well-formed apart from the duplicate binding of the same name.

