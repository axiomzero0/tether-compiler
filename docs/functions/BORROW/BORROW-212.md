# BORROW-212

Walks one match expression arm by arm in source order with the intersection merge.

Source: `cold/sema/borrow_walk.cpp`. Domain: `BORROW`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Walks one match expression arm by arm in source order with the intersection merge.

Match arms are branches; guards and bindings are walked as ordinary reads (TTH-004 section 11.2, TTH-016 section 7).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow_walk.cpp`. On failure it does the following,
without any silent fallback: none beyond the arm walks.

**Preconditions.** arms are MatchArm records produced by the parser; the scrutinee was already type-checked.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(arms x state size).

**Failure paths.** none beyond the arm walks.

**Evidence.** match binding cases of tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** none beyond the arm walks. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   none beyond the arm walks.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: arms are MatchArm records produced by the parser; the scrutinee was already type-checked.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: arms are MatchArm records produced by the parser; the scrutinee was already type-checked.

