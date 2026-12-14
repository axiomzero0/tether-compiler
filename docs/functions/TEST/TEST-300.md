# TEST-300

proves the hello program emits textual IR with the add signature, the checked-add intrinsic, the panic edge, and a typed return.

Source: `tests/unit/codegen/codegen_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves the hello program emits textual IR with the add signature, the checked-add intrinsic, the panic edge, and a typed return.

the two-function call shape is the reference lowering for checked arithmetic under the TTH-009 panic contract (declare-not-define) and TTH-003 checked add.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/codegen/codegen_test.cpp`. On failure it does the following,
without any silent fallback: the case fails when any required pattern is missing or the run does not succeed.

**Preconditions.** the pipeline emits deterministic textual IR at O0.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline run plus one file read.

**Failure paths.** the case fails when any required pattern is missing or the run does not succeed.

**Evidence.** TTH-003 section 8; TTH-009 panic contract.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the case fails when any required pattern is missing or the run does not succeed. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the case fails when any required pattern is missing or the run does not succeed.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the pipeline emits deterministic textual IR at O0.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the pipeline emits deterministic textual IR at O0.

