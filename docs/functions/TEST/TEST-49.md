# TEST-49

Exceeding the instantiation budget emits the capacity diagnostic.

Source: `tests/unit/sema/typecheck_reserved_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Exceeding the instantiation budget emits the capacity diagnostic.

TTH-016 bounded checking: k_max_instantiations plus one distinct Box<[u8; n]> instantiations must trip driver_capacity_exceeded.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_reserved_test.cpp`. On failure it does the following,
without any silent fallback: expect_reject aborts unless the capacity diagnostic is observed.

**Preconditions.** the budget fixture reserves the larger arena so the case finishes building before the limit fires.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one over-budget module bounded by kBudgetLetCount.

**Failure paths.** expect_reject aborts unless the capacity diagnostic is observed.

**Evidence.** the pass line "instantiation_budget_fires" printed by this program's main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** expect_reject aborts unless the capacity diagnostic is observed. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   expect_reject aborts unless the capacity diagnostic is observed.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the budget fixture reserves the larger arena so the case finishes building before the limit fires.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the budget fixture reserves the larger arena so the case finishes building before the limit fires.

