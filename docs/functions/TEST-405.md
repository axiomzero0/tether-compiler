# TEST-405

proves the Profile C accept path: a verdicts file carrying every obligation proven and the assumption authorized lets the run exit zero through the full pipeline.

Source: `tests/conformance/conformance_main.cpp`.

## Tier 1: Beginner

proves the Profile C accept path: a verdicts file carrying every obligation proven and the assumption authorized lets the run exit zero through the full pipeline.

the gate trusts discharged verdicts and authorized requires payloads, so an all-proven file compiles the module end to end (TTH-006 section 4.4).

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a nonzero exit, any diagnostic, or a missing emission artifact aborts through the assert contract.

**Preconditions.** the verdict line names tether.obl.bump.ensures.1 and the authorized line repeats the raw requires payload text.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline run plus one file write.

**Failure paths.** a nonzero exit, any diagnostic, or a missing emission artifact aborts through the assert contract.

**Evidence.** the proven/authorized verdicts file for the bump fixture.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a nonzero exit, any diagnostic, or a missing emission artifact aborts through the assert contract. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the verdict line names tether.obl.bump.ensures.1 and the authorized line repeats the raw requires payload text.

