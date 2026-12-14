# TEST-405

proves the Profile C accept path: a verdicts file carrying every obligation proven and the assumption authorized lets the run exit zero through the full pipeline.

Source: `tests/conformance/conformance_main.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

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

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a nonzero exit, any diagnostic, or a missing emission artifact aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a nonzero exit, any diagnostic, or a missing emission artifact aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the verdict line names tether.obl.bump.ensures.1 and the authorized line repeats the raw requires payload text.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the verdict line names tether.obl.bump.ensures.1 and the authorized line repeats the raw requires payload text.

