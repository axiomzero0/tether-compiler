# TEST-202

Named structs with identical field lists stay distinct nominals.

Source: `tests/unit/sema/typecheck_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Named structs with identical field lists stay distinct nominals.

TTH-003: PointA and PointB with the same x/y u32 fields must not unify, because structural equality is reserved for tuples.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_test.cpp`. On failure it does the following,
without any silent fallback: expect_reject aborts unless binding a PointA value as PointB fails with type_mismatch.

**Preconditions.** both structs derive Copy so the attribute plays no role in the rejection.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two struct declarations and one rejection fixture.

**Failure paths.** expect_reject aborts unless binding a PointA value as PointB fails with type_mismatch.

**Evidence.** the pass line "identical_field_structs_reject" printed by this program's main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** expect_reject aborts unless binding a PointA value as PointB fails with type_mismatch. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   expect_reject aborts unless binding a PointA value as PointB fails with type_mismatch.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: both structs derive Copy so the attribute plays no role in the rejection.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: both structs derive Copy so the attribute plays no role in the rejection.

