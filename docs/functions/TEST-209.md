# TEST-209

A match that covers every variant of the scrutinee enum is accepted.

Source: `tests/unit/sema/typecheck_test.cpp`.

## Tier 1: Beginner

A match that covers every variant of the scrutinee enum is accepted.

TTH-003 exhaustiveness: Red, Green, and Blue arms must satisfy the checker with no wildcard arm.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_test.cpp`. On failure it does the following,
without any silent fallback: expect_accept aborts if any arm fails to type or any diagnostic is emitted.

**Preconditions.** the match is the function's tail expression, the shape used for value-producing matches.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one enum and one three-arm match.

**Failure paths.** expect_accept aborts if any arm fails to type or any diagnostic is emitted.

**Evidence.** the pass line "match_exhaustive_accept" printed by this program's main.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** expect_accept aborts if any arm fails to type or any diagnostic is emitted. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the match is the function's tail expression, the shape used for value-producing matches.

