# TEST-203

A generic struct type used without its explicit arguments is rejected.

Source: `tests/unit/sema/typecheck_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

A generic struct type used without its explicit arguments is rejected.

TTH-003 explicit instantiation: Box declared with parameter T must be spelled Box<...>, so the bare path must fail with type_generic_argument_required.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_test.cpp`. On failure it does the following,
without any silent fallback: expect_reject aborts unless the exact diagnostic id is observed.

**Preconditions.** the generic parameter list is attached to the StructDecl directly because d_struct takes no generic parameters.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one struct with one generic parameter and one rejection fixture.

**Failure paths.** expect_reject aborts unless the exact diagnostic id is observed.

**Evidence.** the pass line "missing_generic_args_reject" printed by this program's main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** expect_reject aborts unless the exact diagnostic id is observed. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   expect_reject aborts unless the exact diagnostic id is observed.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the generic parameter list is attached to the StructDecl directly because d_struct takes no generic parameters.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the generic parameter list is attached to the StructDecl directly because d_struct takes no generic parameters.

