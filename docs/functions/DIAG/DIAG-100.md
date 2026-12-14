# DIAG-100

Maps every diagnostic identifier to its fixed canonical message text.

Source: `cold/core/diag.cpp`. Domain: `DIAG`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Maps every diagnostic identifier to its fixed canonical message text.

The exact violated rule must be named identically on every run (TTH-002 section 15.3).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/core/diag.cpp`. On failure it does the following,
without any silent fallback: none; unknown ids render as "unknown diagnostic".

**Preconditions.** the table covers every DiagId declared in diag.hpp.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) per lookup; no allocation; the switch is flat and bounded.

**Failure paths.** none; unknown ids render as "unknown diagnostic".

**Evidence.** diag message completeness is asserted by exhaustive id sampling in sema tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** none; unknown ids render as "unknown diagnostic". The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   none; unknown ids render as "unknown diagnostic".
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the table covers every DiagId declared in diag.hpp.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the table covers every DiagId declared in diag.hpp.

