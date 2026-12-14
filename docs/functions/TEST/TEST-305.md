# TEST-305

proves signed i32 checked add emits the signed overflow intrinsic and keeps the plain unsigned intrinsic out.

Source: `tests/unit/codegen/codegen_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves signed i32 checked add emits the signed overflow intrinsic and keeps the plain unsigned intrinsic out.

TTH-003 checked arithmetic must select the intrinsic by operand signedness; a signed add must never reuse the unsigned path.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/codegen/codegen_test.cpp`. On failure it does the following,
without any silent fallback: the case fails when the signed intrinsic is missing or the unsigned intrinsic appears.

**Preconditions.** i32 parameters lower to i32 with a checked add.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline run plus one file read.

**Failure paths.** the case fails when the signed intrinsic is missing or the unsigned intrinsic appears.

**Evidence.** TTH-003 section 8 checked arithmetic.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the case fails when the signed intrinsic is missing or the unsigned intrinsic appears. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the case fails when the signed intrinsic is missing or the unsigned intrinsic appears.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: i32 parameters lower to i32 with a checked add.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: i32 parameters lower to i32 with a checked add.

