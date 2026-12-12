# TEST-17

A reborrow derives a child loan from the parent handle and both terminate cleanly.

Source: `tests/unit/sema/borrow_cases.cpp`.

## Tier 1: Beginner

A reborrow derives a child loan from the parent handle and both terminate cleanly.

a reborrow must derive a child loan from the parent handle and terminate cleanly.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/borrow_cases.cpp`. On failure it does the following,
without any silent fallback: a failed assert in expect_accept aborts the binary (-UNDEBUG) before the pass line.

**Preconditions.** the type checker accepted the fixture before the borrow checker runs.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(source) check of a small fixture.

**Failure paths.** a failed assert in expect_accept aborts the binary (-UNDEBUG) before the pass line.

**Evidence.** the zero-diagnostic assertions of expect_accept; listed in the case table.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a failed assert in expect_accept aborts the binary (-UNDEBUG) before the pass line. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the type checker accepted the fixture before the borrow checker runs.

