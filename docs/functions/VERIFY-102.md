# VERIFY-102

Loads a verdicts file into a map keyed by obligation id.

Source: `cold/verify/verify_write.cpp`.

## Tier 1: Beginner

Loads a verdicts file into a map keyed by obligation id.

The verdict file is the harness-to-compiler evidence channel

**Inputs and outputs.** The contract comes from the source comment block of
`cold/verify/verify_write.cpp`. On failure it does the following,
without any silent fallback: a missing file or a malformed line yields an empty or partial

**Preconditions.** the documented line format (proven|unproven <id>); comment

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(file bytes).

**Failure paths.** a missing file or a malformed line yields an empty or partial

**Evidence.** verdict loading unit cases in tests/unit/verify/verify_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing file or a malformed line yields an empty or partial There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the documented line format (proven|unproven <id>); comment

