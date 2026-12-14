# BORROW-100

Interns a place for a binding root and projection steps, deduplicating structurally.

Source: `cold/sema/borrow.cpp`. Domain: `BORROW`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Interns a place for a binding root and projection steps, deduplicating structurally.

Field-sensitive tracking needs one canonical record per accessed path; new sub-places inherit their parent state (TTH-004 section 9.2).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow.cpp`. On failure it does the following,
without any silent fallback: reports driver_capacity_exceeded once and returns kNoPlace beyond the place budget.

**Preconditions.** deeper projections than kMaxPlaceSteps reuse the truncated prefix conservatively.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(interned places) per lookup.

**Failure paths.** reports driver_capacity_exceeded once and returns kNoPlace beyond the place budget.

**Evidence.** field-sensitivity cases of tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** reports driver_capacity_exceeded once and returns kNoPlace beyond the place budget. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   reports driver_capacity_exceeded once and returns kNoPlace beyond the place budget.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: deeper projections than kMaxPlaceSteps reuse the truncated prefix conservatively.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: deeper projections than kMaxPlaceSteps reuse the truncated prefix conservatively.

