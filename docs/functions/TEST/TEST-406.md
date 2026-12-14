# TEST-406

proves the Profile C unproven arm: one unproven required obligation exits nonzero with verify_unproven_obligation.

Source: `tests/conformance/conformance_main.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves the Profile C unproven arm: one unproven required obligation exits nonzero with verify_unproven_obligation.

the gate trusts verdicts only when every required id is proven; an unproven entry must block compilation by name.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a success exit or a missing gate diagnostic aborts through the assert contract.

**Preconditions.** an unproven entry keeps the verdict map nonempty so the missing-verdicts arm does not fire first.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline run through the gate.

**Failure paths.** a success exit or a missing gate diagnostic aborts through the assert contract.

**Evidence.** verify_unproven_obligation (9010) through the run_source sink.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a success exit or a missing gate diagnostic aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a success exit or a missing gate diagnostic aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: an unproven entry keeps the verdict map nonempty so the missing-verdicts arm does not fire first.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: an unproven entry keeps the verdict map nonempty so the missing-verdicts arm does not fire first.

