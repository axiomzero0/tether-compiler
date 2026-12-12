# TEST-406

proves the Profile C unproven arm: one unproven required obligation exits nonzero with verify_unproven_obligation.

Source: `tests/conformance/conformance_main.cpp`.

## Tier 1: Beginner

proves the Profile C unproven arm: one unproven required obligation exits nonzero with verify_unproven_obligation.

the gate trusts verdicts only when every required id is proven; an unproven entry must block compilation by name.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a success exit or a missing gate diagnostic aborts through the assert contract.

**Preconditions.** an unproven entry keeps the verdict map nonempty so the missing-verdicts arm does not fire first.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline run through the gate.

**Failure paths.** a success exit or a missing gate diagnostic aborts through the assert contract.

**Evidence.** verify_unproven_obligation (9010) through the run_source sink.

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
   an unproven entry keeps the verdict map nonempty so the missing-verdicts arm does not fire first.

