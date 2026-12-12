# TEST-407

proves the honest generation contract: a violated contract (ensures result >= 1_u32 over a body returning 0_u32) still exits zero under Profile B because generation is not discharge, and the manifest records the obligation the harness will classify SAT.

Source: `tests/conformance/conformance_main.cpp`.

## Tier 1: Beginner

proves the honest generation contract: a violated contract (ensures result >= 1_u32 over a body returning 0_u32) still exits zero under Profile B because generation is not discharge, and the manifest records the obligation the harness will classify SAT.

TTH-006 keeps the compiler and the proof harness separate; the compiler must never claim a verdict it cannot know, so this row pins generation-only behavior and the case name documents the violation.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a nonzero exit or a manifest without tether.obl.guarded.ensures.1 aborts through the assert contract.

**Preconditions.** the gate trusts verdicts by design, so violation detection belongs to the external harness, not to generation.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline run plus one file read.

**Failure paths.** a nonzero exit or a manifest without tether.obl.guarded.ensures.1 aborts through the assert contract.

**Evidence.** tether.obl.guarded.ensures.1 with payload "result >= 1_u32" in the on-disk manifest.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a nonzero exit or a manifest without tether.obl.guarded.ensures.1 aborts through the assert contract. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the gate trusts verdicts by design, so violation detection belongs to the external harness, not to generation.

