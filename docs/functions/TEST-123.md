# TEST-123

Reports whether the session sink holds at least one diagnostic with the given id.

Source: `tests/unit/verify/verify_test.cpp`.

## Tier 1: Beginner

Reports whether the session sink holds at least one diagnostic with the given id.

cases assert rule identities, not diagnostic ordering.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/verify/verify_test.cpp`. On failure it does the following,
without any silent fallback: a wrong answer surfaces as a failed assert in the calling case.

**Preconditions.** the sink keeps every diagnostic of the run in its records.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(diagnostics) scan per call.

**Failure paths.** a wrong answer surfaces as a failed assert in the calling case.

**Evidence.** used by the rejection and gate cases of this program.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a wrong answer surfaces as a failed assert in the calling case. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the sink keeps every diagnostic of the run in its records.

