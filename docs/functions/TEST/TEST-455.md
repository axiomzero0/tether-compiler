# TEST-455

The struct-by-value parameter gate row.

Source: `tests/conformance/conformance_rows3.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

The struct-by-value parameter gate row.

aggregate-by-value parameters are beyond the 0.1 value stack (scalars and pointers only); the row pins that the rejection is the honest construct diagnostic with a zero exit-0 acceptance never possible.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_rows3.cpp`. On failure it does the following,
without any silent fallback: a wrong exit code or a missing construct diagnostic aborts through the assert contract.

**Preconditions.** borrow checking may fire first with the ownership diagnostic; the row asserts the construct gate when lowering is reached, so the fixture keeps the parameter read-only.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline run.

**Failure paths.** a wrong exit code or a missing construct diagnostic aborts through the assert contract.

**Evidence.** lower_unsupported_construct at the callee parameter in this fixture.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a wrong exit code or a missing construct diagnostic aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a wrong exit code or a missing construct diagnostic aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: borrow checking may fire first with the ownership diagnostic; the row asserts the construct gate when lowering is reached, so the fixture keeps the parameter read-only.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: borrow checking may fire first with the ownership diagnostic; the row asserts the construct gate when lowering is reached, so the fixture keeps the parameter read-only.

