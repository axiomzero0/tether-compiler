# SEMA-100

Validates a function declaration signature, registers it in the declaration tables, and appends its model entry.

Source: `cold/sema/typecheck_decl.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Validates a function declaration signature, registers it in the declaration tables, and appends its model entry.

Two-phase resolution requires every signature registered before any body is checked.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_decl.cpp`. On failure it does the following,
without any silent fallback: emits reserved, duplicate, lifetime, unsized, contract, layout, and effect diagnostics.

**Preconditions.** called during phase one for every function-shaped declaration.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(parameters) plus table inserts.

**Failure paths.** emits reserved, duplicate, lifetime, unsized, contract, layout, and effect diagnostics.

**Evidence.** signature and model tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits reserved, duplicate, lifetime, unsized, contract, layout, and effect diagnostics. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits reserved, duplicate, lifetime, unsized, contract, layout, and effect diagnostics.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: called during phase one for every function-shaped declaration.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: called during phase one for every function-shaped declaration.

