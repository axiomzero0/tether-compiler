# TEST-59

proves the bounded-walk protocol: a while loop keeps the obligation encoded, stamps a nonempty limitation, and counts the function in bound_limited.

Source: `tests/unit/verify/verify_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves the bounded-walk protocol: a while loop keeps the obligation encoded, stamps a nonempty limitation, and counts the function in bound_limited.

generation must record what the bound excludes instead of pretending an unrolled prefix proves the contract (CEP-SMT-01 section 2.2).

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/verify/verify_test.cpp`. On failure it does the following,
without any silent fallback: a missing limitation, an empty query, or a wrong bound_limited count aborts through the assert contract.

**Preconditions.** the loop body is outside the encoding subset but the trailing return path stays inside it.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one front-end pass plus one bounded walk.

**Failure paths.** a missing limitation, an empty query, or a wrong bound_limited count aborts through the assert contract.

**Evidence.** the clamp fixture with limitation "loops bounded out".

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing limitation, an empty query, or a wrong bound_limited count aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing limitation, an empty query, or a wrong bound_limited count aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the loop body is outside the encoding subset but the trailing return path stays inside it.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the loop body is outside the encoding subset but the trailing return path stays inside it.

