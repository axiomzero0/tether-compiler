# TEST-214

A constant accepts an evaluable declared type, while an unknown type or a missing annotation is rejected.

Source: `tests/unit/sema/typecheck_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

A constant accepts an evaluable declared type, while an unknown type or a missing annotation is rejected.

TTH-016 const contract: the typed LIMIT must check, and the Bogus-typed and unannotated forms must name type_unknown and type_no_inference.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_test.cpp`. On failure it does the following,
without any silent fallback: the accepting fixture aborts on any diagnostic; each rejecting fixture aborts unless its exact id is observed.

**Preconditions.** d_const marks the VarDecl with is_const so the checker takes the constant path.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** three fixtures, one per verdict.

**Failure paths.** the accepting fixture aborts on any diagnostic; each rejecting fixture aborts unless its exact id is observed.

**Evidence.** the pass line "const_decl_check" printed by this program's main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the accepting fixture aborts on any diagnostic; each rejecting fixture aborts unless its exact id is observed. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the accepting fixture aborts on any diagnostic; each rejecting fixture aborts unless its exact id is observed.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: d_const marks the VarDecl with is_const so the checker takes the constant path.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: d_const marks the VarDecl with is_const so the checker takes the constant path.

