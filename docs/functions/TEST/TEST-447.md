# TEST-447

proves the inclusive counted loop compiles end to end: 0..=4 carries the header cmp_le and the latch cmp_eq exit at the end value.

Source: `tests/conformance/conformance_rows2.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves the inclusive counted loop compiles end to end: 0..=4 carries the header cmp_le and the latch cmp_eq exit at the end value.

the inclusive range is the loop form whose termination depends on the latch exit (the counted-loop review wave); the row pins both comparison shapes textually.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_rows2.cpp`. On failure it does the following,
without any silent fallback: a nonzero exit, any diagnostic, or a missing cmp_le or latch cmp_eq aborts through the assert contract.

**Preconditions.** the latch exits at equality before the wrapping increment restarts the range.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline run plus one file read.

**Failure paths.** a nonzero exit, any diagnostic, or a missing cmp_le or latch cmp_eq aborts through the assert contract.

**Evidence.** an icmp ule and an icmp eq in the emitted IR of this fixture.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a nonzero exit, any diagnostic, or a missing cmp_le or latch cmp_eq aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a nonzero exit, any diagnostic, or a missing cmp_le or latch cmp_eq aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the latch exits at equality before the wrapping increment restarts the range.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the latch exits at equality before the wrapping increment restarts the range.

