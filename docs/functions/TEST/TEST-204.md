# TEST-204

A generic call with explicit arguments checks the declared trait bound; with the impl present it is accepted and without it the bound fails.

Source: `tests/unit/sema/typecheck_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

A generic call with explicit arguments checks the declared trait bound; with the impl present it is accepted and without it the bound fails.

TTH-015 generic dispatch: loudest<T: Shout> must verify Cat: Shout through the impl table, so the missing impl must surface as a rejection.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_test.cpp`. On failure it does the following,
without any silent fallback: the accepting fixture aborts on any diagnostic; the rejecting fixture aborts unless type_mismatch is observed.

**Preconditions.** trait, struct, impl, and function names intern to one stable id set across both fixtures.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two full fixtures, one per verdict.

**Failure paths.** the accepting fixture aborts on any diagnostic; the rejecting fixture aborts unless type_mismatch is observed.

**Evidence.** the pass line "unchecked_generic_bound_reject" printed by this program's main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the accepting fixture aborts on any diagnostic; the rejecting fixture aborts unless type_mismatch is observed. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the accepting fixture aborts on any diagnostic; the rejecting fixture aborts unless type_mismatch is observed.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: trait, struct, impl, and function names intern to one stable id set across both fixtures.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: trait, struct, impl, and function names intern to one stable id set across both fixtures.

