# TEST-414

Reports whether the sink holds at least one diagnostic with the given id.

Source: `tests/conformance/conformance_main.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Reports whether the sink holds at least one diagnostic with the given id.

the Profile C rejection rows must name the exact gate diagnostic, not merely exit nonzero.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a wrong answer surfaces as a failed assert in the calling row.

**Preconditions.** the sink keeps every diagnostic of the run in its records.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(diagnostics) scan per call.

**Failure paths.** a wrong answer surfaces as a failed assert in the calling row.

**Evidence.** the Profile C rejection rows of this suite.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a wrong answer surfaces as a failed assert in the calling row. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a wrong answer surfaces as a failed assert in the calling row.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the sink keeps every diagnostic of the run in its records.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the sink keeps every diagnostic of the run in its records.

