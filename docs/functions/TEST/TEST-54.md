# TEST-54

Builds the hand-constructed demo manifest: one required encoded obligation and one requires assumption.

Source: `tests/unit/verify/verify_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Builds the hand-constructed demo manifest: one required encoded obligation and one requires assumption.

the artifact and gate cases pin the write, load, and gate contracts on a manifest whose records are known exactly.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/verify/verify_test.cpp`. On failure it does the following,
without any silent fallback: none; the records carry the constants of this program.

**Preconditions.** ProofObligation and TrustedAssumption are plain record types.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** constant.

**Failure paths.** none; the records carry the constants of this program.

**Evidence.** used by every gate case of this program.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** none; the records carry the constants of this program. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   none; the records carry the constants of this program.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: ProofObligation and TrustedAssumption are plain record types.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: ProofObligation and TrustedAssumption are plain record types.

