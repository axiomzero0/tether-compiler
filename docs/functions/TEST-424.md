# TEST-424

proves a for loop over an integer range compiles end to end as a counted loop with the header bound test and the counter step in the emitted IR.

Source: `tests/conformance/conformance_main.cpp`.

## Tier 1: Beginner

proves a for loop over an integer range compiles end to end as a counted loop with the header bound test and the counter step in the emitted IR.

the counted-loop family is the 0.1 answer to TTH-016-OQ-022; the emitted code must show the comparison against the upper bound and the by-one advance of the counter.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a nonzero exit, any diagnostic, or a missing bound test and counter increment aborts through the assert contract.

**Preconditions.** the emitted artifact is textual IR; the range is exclusive.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline run plus one file read.

**Failure paths.** a nonzero exit, any diagnostic, or a missing bound test and counter increment aborts through the assert contract.

**Evidence.** icmp ult and the add of 1 in the emitted IR of this fixture.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a nonzero exit, any diagnostic, or a missing bound test and counter increment aborts through the assert contract. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the emitted artifact is textual IR; the range is exclusive.

