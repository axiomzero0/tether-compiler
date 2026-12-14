# BORROW-214

Discharges one scope frame: deferred actions run, then destruction obligations are checked.

Source: `cold/sema/borrow_walk.cpp`. Domain: `BORROW`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Discharges one scope frame: deferred actions run, then destruction obligations are checked.

defer actions execute in reverse registration order; unaccounted non-copy owned bindings are errors (TTH-004 sections 10.1, 10.7).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow_walk.cpp`. On failure it does the following,
without any silent fallback: emits missing_destruction.

**Preconditions.** the frame index names a live frame.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(frame slots + defers).

**Failure paths.** emits missing_destruction.

**Evidence.** defer and scope-exit cases of tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits missing_destruction. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits missing_destruction.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the frame index names a live frame.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the frame index names a live frame.

