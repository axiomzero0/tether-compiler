# TEST-218

Methods declared for Self on an impl resolve through their receiver, and unknown methods are rejected.

Source: `tests/unit/sema/typecheck_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Methods declared for Self on an impl resolve through their receiver, and unknown methods are rejected.

TTH-015 method resolution: cat.speak() must typecheck through the inherent impl while a u32 receiver must fail with name_undefined.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_test.cpp`. On failure it does the following,
without any silent fallback: the accepting fixture aborts on any diagnostic; the rejecting fixture aborts unless name_undefined is observed.

**Preconditions.** d_self_param marks the receiver parameter so the checker binds Self.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two fixtures, one per verdict.

**Failure paths.** the accepting fixture aborts on any diagnostic; the rejecting fixture aborts unless name_undefined is observed.

**Evidence.** the pass line "method_call_self" printed by this program's main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the accepting fixture aborts on any diagnostic; the rejecting fixture aborts unless name_undefined is observed. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the accepting fixture aborts on any diagnostic; the rejecting fixture aborts unless name_undefined is observed.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: d_self_param marks the receiver parameter so the checker binds Self.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: d_self_param marks the receiver parameter so the checker binds Self.

