# TEST-205

Two impls of the same trait for the same target type are rejected.

Source: `tests/unit/sema/typecheck_test.cpp`.

## Tier 1: Beginner

Two impls of the same trait for the same target type are rejected.

TTH-015 coherence: the duplicate registration must be rejected with name_duplicate.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_test.cpp`. On failure it does the following,
without any silent fallback: expect_reject aborts unless the exact diagnostic id is observed.

**Preconditions.** both impl blocks are empty, so only the registration clash can fail.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one trait, one struct, two impls, one fixture.

**Failure paths.** expect_reject aborts unless the exact diagnostic id is observed.

**Evidence.** the pass line "duplicate_impl_reject" printed by this program's main.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** expect_reject aborts unless the exact diagnostic id is observed. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   both impl blocks are empty, so only the registration clash can fail.

