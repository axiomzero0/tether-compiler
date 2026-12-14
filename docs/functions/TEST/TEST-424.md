# TEST-424

proves the payload-less enum-variant match compiles end to end and its IR compares the scrutinee against the declared discriminants.

Source: `tests/conformance/conformance_main.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves the payload-less enum-variant match compiles end to end and its IR compares the scrutinee against the declared discriminants.

qualified variant arms are the enum decision surface (TTH-003 section 8.3); the flat 0.1 name space resolves Color::Red to the declared variant, and lowering must emit the discriminant chain.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a nonzero exit, any diagnostic, or a missing discriminant comparison in the emitted IR aborts through the assert contract.

**Preconditions.** implicit discriminants count from zero; the emitted artifact is textual IR.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline run plus one file read.

**Failure paths.** a nonzero exit, any diagnostic, or a missing discriminant comparison in the emitted IR aborts through the assert contract.

**Evidence.** three icmp eq comparisons in the emitted IR of this fixture.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a nonzero exit, any diagnostic, or a missing discriminant comparison in the emitted IR aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a nonzero exit, any diagnostic, or a missing discriminant comparison in the emitted IR aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: implicit discriminants count from zero; the emitted artifact is textual IR.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: implicit discriminants count from zero; the emitted artifact is textual IR.

