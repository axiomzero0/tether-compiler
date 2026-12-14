# TEST-426

proves a for loop over an integer range compiles end to end as a counted loop with the header bound test and the counter step in the emitted IR.

Source: `tests/conformance/conformance_main.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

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

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a nonzero exit, any diagnostic, or a missing bound test and counter increment aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a nonzero exit, any diagnostic, or a missing bound test and counter increment aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the emitted artifact is textual IR; the range is exclusive.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the emitted artifact is textual IR; the range is exclusive.

