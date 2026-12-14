# TEST-60

proves the translation-failure protocol: an ensures payload using a call is recorded, never silently dropped.

Source: `tests/unit/verify/verify_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves the translation-failure protocol: an ensures payload using a call is recorded, never silently dropped.

calls are outside the 0.1 encoding subset; the obligation must carry translation_failure so the Profile C gate can never discharge it.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/verify/verify_test.cpp`. On failure it does the following,
without any silent fallback: an encoded status, a nonempty query file, or a zero failure count aborts through the assert contract.

**Preconditions.** expr_call is unencodable and the body itself stays inside the subset.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one front-end pass plus one bounded walk.

**Failure paths.** an encoded status, a nonempty query file, or a zero failure count aborts through the assert contract.

**Evidence.** the probe fixture with payload "flag(result)".

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** an encoded status, a nonempty query file, or a zero failure count aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   an encoded status, a nonempty query file, or a zero failure count aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: expr_call is unencodable and the body itself stays inside the subset.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: expr_call is unencodable and the body itself stays inside the subset.

