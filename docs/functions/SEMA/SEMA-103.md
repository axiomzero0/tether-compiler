# SEMA-103

Validates an impl declaration: target typing, trait existence, duplicate rejection, method signatures, effect narrowing, and operator restrictions.

Source: `cold/sema/typecheck_decl.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Validates an impl declaration: target typing, trait existence, duplicate rejection, method signatures, effect narrowing, and operator restrictions.

Implementations may narrow a trait's effects, never widen; operator impls may not declare io or block (TTH-007-OQ-001, TTH-015-OQ-017).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_decl.cpp`. On failure it does the following,
without any silent fallback: emits type_unknown, name_duplicate, effect_missing, effect_operator_restriction, and signature diagnostics.

**Preconditions.** called once per impl in phase one; Self resolves to the target while signatures are checked.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(methods) signature validation plus table lookups.

**Failure paths.** emits type_unknown, name_duplicate, effect_missing, effect_operator_restriction, and signature diagnostics.

**Evidence.** effect lattice and operator restriction tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits type_unknown, name_duplicate, effect_missing, effect_operator_restriction, and signature diagnostics. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits type_unknown, name_duplicate, effect_missing, effect_operator_restriction, and signature diagnostics.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: called once per impl in phase one; Self resolves to the target while signatures are checked.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: called once per impl in phase one; Self resolves to the target while signatures are checked.

