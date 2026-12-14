# SEMA-201

Emits one diagnostic through the state sink and increments the error counter for errors.

Source: `cold/sema/typecheck_types.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Emits one diagnostic through the state sink and increments the error counter for errors.

Every stage funnels findings through one place so counting stays exact.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_types.cpp`. On failure it does the following,
without any silent fallback: none; unknown ids keep the types stage.

**Preconditions.** the sink is non-null and accepts every diagnostic id of core/diag.hpp.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) plus the sink's bounded insert.

**Failure paths.** none; unknown ids keep the types stage.

**Evidence.** every sema unit test asserts emitted ids.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** none; unknown ids keep the types stage. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   none; unknown ids keep the types stage.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the sink is non-null and accepts every diagnostic id of core/diag.hpp.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the sink is non-null and accepts every diagnostic id of core/diag.hpp.

