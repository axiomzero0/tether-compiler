# TEST-55

proves SEMA-114's rejection arm: a requires payload of non-bool type emits verify_contract_not_bool.

Source: `tests/unit/verify/verify_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves SEMA-114's rejection arm: a requires payload of non-bool type emits verify_contract_not_bool.

contracts must carry one defined meaning whether or not proof is enabled; a u32 payload has no truth value.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/verify/verify_test.cpp`. On failure it does the following,
without any silent fallback: the case fails when the diagnostic is absent or the front end stayed clean.

**Preconditions.** the sum small + delta types as u32.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one front-end pass.

**Failure paths.** the case fails when the diagnostic is absent or the front end stayed clean.

**Evidence.** verify_contract_not_bool (9012).

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the case fails when the diagnostic is absent or the front end stayed clean. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the case fails when the diagnostic is absent or the front end stayed clean.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the sum small + delta types as u32.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the sum small + delta types as u32.

