# BORROW-208

Applies the write effect of an assignment target.

Source: `cold/sema/borrow_walk_expr.cpp`. Domain: `BORROW`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Applies the write effect of an assignment target.

Writes need mutability consent, initialization is restored on reassignment, and loans block conflicting writes (TTH-004 sections 9.5, 7.1).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow_walk_expr.cpp`. On failure it does the following,
without any silent fallback: emits borrow_conflict for loan-overlapped targets.

**Preconditions.** mutability enforcement of plain bindings is the type checker's contract.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(loans + places).

**Failure paths.** emits borrow_conflict for loan-overlapped targets.

**Evidence.** reinitialization and loan-conflict cases of tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits borrow_conflict for loan-overlapped targets. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits borrow_conflict for loan-overlapped targets.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: mutability enforcement of plain bindings is the type checker's contract.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: mutability enforcement of plain bindings is the type checker's contract.

