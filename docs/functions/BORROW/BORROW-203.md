# BORROW-203

Moves the value of one tracked place into its destination.

Source: `cold/sema/borrow_walk.cpp`. Domain: `BORROW`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Moves the value of one tracked place into its destination.

Affine ownership moves require initialization and no conflicting loans (TTH-004 sections 2.5, 3.2, 14.6).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow_walk.cpp`. On failure it does the following,
without any silent fallback: emits use_uninitialized, use_after_move, or move_of_borrowed; on success the source becomes Moved.

**Preconditions.** the move was written explicitly in source; the type checker rejected implicit transfers.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(loans).

**Failure paths.** emits use_uninitialized, use_after_move, or move_of_borrowed; on success the source becomes Moved.

**Evidence.** explicit-move and move-of-borrowed cases of tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits use_uninitialized, use_after_move, or move_of_borrowed; on success the source becomes Moved. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits use_uninitialized, use_after_move, or move_of_borrowed; on success the source becomes Moved.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the move was written explicitly in source; the type checker rejected implicit transfers.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the move was written explicitly in source; the type checker rejected implicit transfers.

