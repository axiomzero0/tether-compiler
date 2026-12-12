# TEST-404

proves the Profile C missing-verdicts arm: a gated run without a verdicts file exits nonzero with verify_missing_verdicts.

Source: `tests/conformance/conformance_main.cpp`.

## Tier 1: Beginner

proves the Profile C missing-verdicts arm: a gated run without a verdicts file exits nonzero with verify_missing_verdicts.

a missing or malformed verdict file must fail the gate loudly instead of counting as silence (TTH-RULE-004).

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a success exit or a missing gate diagnostic aborts through the assert contract.

**Preconditions.** load_verdicts yields an empty map for an absent file and the gate short-circuits on it.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline run through the gate.

**Failure paths.** a success exit or a missing gate diagnostic aborts through the assert contract.

**Evidence.** verify_missing_verdicts (9013) through the run_source sink.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a success exit or a missing gate diagnostic aborts through the assert contract. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   load_verdicts yields an empty map for an absent file and the gate short-circuits on it.

