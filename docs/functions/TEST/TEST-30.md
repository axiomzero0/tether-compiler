# TEST-30

An exclusive loan created in a branch and never terminated blocks later loans on the owner past the join.

Source: `tests/unit/sema/borrow_cases.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

An exclusive loan created in a branch and never terminated blocks later loans on the owner past the join.

an unterminated loan created in a branch must survive the flow merge at the join.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/borrow_cases.cpp`. On failure it does the following,
without any silent fallback: a failed assert in expect_borrow_reject aborts the binary (-UNDEBUG).

**Preconditions.** the type checker accepted the fixture before the borrow checker runs.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(source) check of a small fixture.

**Failure paths.** a failed assert in expect_borrow_reject aborts the binary (-UNDEBUG).

**Evidence.** the borrow_conflict assert of expect_borrow_reject; listed in the case table.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a failed assert in expect_borrow_reject aborts the binary (-UNDEBUG). The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a failed assert in expect_borrow_reject aborts the binary (-UNDEBUG).
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the type checker accepted the fixture before the borrow checker runs.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the type checker accepted the fixture before the borrow checker runs.

