# CORE-100

Maps a stage to its canonical lowercase spelling.

Source: `cold/core/diag.cpp`. Domain: `CORE`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Maps a stage to its canonical lowercase spelling.

Machine readers key on the stage token.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/core/diag.cpp`. On failure it does the following,
without any silent fallback: none; unknown values render as "lex" through the switch default.

**Preconditions.** stage fits the enumeration.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1); no allocation.

**Failure paths.** none; unknown values render as "lex" through the switch default.

**Evidence.** format_diagnostic tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** none; unknown values render as "lex" through the switch default. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   none; unknown values render as "lex" through the switch default.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: stage fits the enumeration.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: stage fits the enumeration.

