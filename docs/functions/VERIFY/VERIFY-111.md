# VERIFY-111

Undocumented function.

Source: `cold/verify/verify_encode.cpp`. Domain: `VERIFY`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

This function's contract is not documented in source.

The source carries no WHY line for this function.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/verify/verify_encode.cpp`. On failure it does the following,
without any silent fallback: The source carries no FAILURE line; failures are unreviewed.

**Preconditions.** expr_stmt nodes wrap their inner expression in lhs.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** bounded by the walk budgets.

**Failure paths.** Failure paths are unreviewed in source.

**Evidence.** assignment unit cases.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** No failure contract is documented in source. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   No failure contract is documented in source.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: expr_stmt nodes wrap their inner expression in lhs.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: expr_stmt nodes wrap their inner expression in lhs.

