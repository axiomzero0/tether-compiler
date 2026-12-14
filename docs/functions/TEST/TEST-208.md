# TEST-208

A match that covers every variant of the scrutinee enum is accepted.

Source: `tests/unit/sema/typecheck_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

A match that covers every variant of the scrutinee enum is accepted.

TTH-003 exhaustiveness: Red, Green, and Blue arms must satisfy the checker with no wildcard arm.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_test.cpp`. On failure it does the following,
without any silent fallback: expect_accept aborts if any arm fails to type or any diagnostic is emitted.

**Preconditions.** the match is the function's tail expression, the shape used for value-producing matches.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one enum and one three-arm match.

**Failure paths.** expect_accept aborts if any arm fails to type or any diagnostic is emitted.

**Evidence.** the pass line "match_exhaustive_accept" printed by this program's main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** expect_accept aborts if any arm fails to type or any diagnostic is emitted. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   expect_accept aborts if any arm fails to type or any diagnostic is emitted.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the match is the function's tail expression, the shape used for value-producing matches.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the match is the function's tail expression, the shape used for value-producing matches.

