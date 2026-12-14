# TEST-35

drop(value) is the explicit terminal action: the binding discharges without diagnostics.

Source: `tests/unit/sema/borrow_cases.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

drop(value) is the explicit terminal action: the binding discharges without diagnostics.

drop(value) must count as a terminal action that discharges the obligation.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/borrow_cases.cpp`. On failure it does the following,
without any silent fallback: a failed assert in expect_accept aborts the binary (-UNDEBUG) before the pass line.

**Preconditions.** the type checker accepted the fixture before the borrow checker runs.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(source) check of a small fixture.

**Failure paths.** a failed assert in expect_accept aborts the binary (-UNDEBUG) before the pass line.

**Evidence.** the zero-diagnostic assertions of expect_accept; listed in the case table.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a failed assert in expect_accept aborts the binary (-UNDEBUG) before the pass line. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a failed assert in expect_accept aborts the binary (-UNDEBUG) before the pass line.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the type checker accepted the fixture before the borrow checker runs.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the type checker accepted the fixture before the borrow checker runs.

