# DIAG-101

Renders one diagnostic as its canonical single-line text form.

Source: `cold/core/diag.cpp`. Domain: `DIAG`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Renders one diagnostic as its canonical single-line text form.

Golden tests and CI logs compare this exact rendering.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/core/diag.cpp`. On failure it does the following,
without any silent fallback: none; formatting only.

**Preconditions.** positions are small enough for decimal rendering.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one string allocation; components are appended once.

**Failure paths.** none; formatting only.

**Evidence.** format assertions in tests/unit/core/diag_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** none; formatting only. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   none; formatting only.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: positions are small enough for decimal rendering.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: positions are small enough for decimal rendering.

