# TEST-400

asserts one source is rejected by the pipeline with the given diagnostic id.

Source: `tests/conformance/conformance_main.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

asserts one source is rejected by the pipeline with the given diagnostic id.

every SYN row must name the exact violated rule through the sink, not merely exit nonzero.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: aborts when the exit code is not diagnostics or the expected id is absent.

**Preconditions.** the source fails at exactly one stage of the pipeline.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline run plus a diagnostic scan.

**Failure paths.** aborts when the exit code is not diagnostics or the expected id is absent.

**Evidence.** used by every rejection row of this suite.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** aborts when the exit code is not diagnostics or the expected id is absent. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   aborts when the exit code is not diagnostics or the expected id is absent.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the source fails at exactly one stage of the pipeline.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the source fails at exactly one stage of the pipeline.

