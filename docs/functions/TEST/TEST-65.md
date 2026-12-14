# TEST-65

proves the gate's authorization arm: a proven obligation with an unauthorized assumption fails with verify_unauthorized_assumption.

Source: `tests/unit/verify/verify_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves the gate's authorization arm: a proven obligation with an unauthorized assumption fails with verify_unauthorized_assumption.

trusted requires clauses lean on the verdicts file; a missing authorized line must block Profile C (TTH-006 section 4.4).

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/verify/verify_test.cpp`. On failure it does the following,
without any silent fallback: a passing gate or a missing diagnostic aborts through the assert contract.

**Preconditions.** the obligation is proven and encoded so only the assumption check can fail.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one gate run over the demo manifest.

**Failure paths.** a passing gate or a missing diagnostic aborts through the assert contract.

**Evidence.** verify_unauthorized_assumption (9014).

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a passing gate or a missing diagnostic aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a passing gate or a missing diagnostic aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the obligation is proven and encoded so only the assumption check can fail.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the obligation is proven and encoded so only the assumption check can fail.

