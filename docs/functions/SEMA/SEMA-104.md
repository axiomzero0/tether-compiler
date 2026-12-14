# SEMA-104

Checks a let, const, or static local declaration for annotation, initialization, and transfer mode.

Source: `cold/sema/typecheck_pattern.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Checks a let, const, or static local declaration for annotation, initialization, and transfer mode.

No-inference, unsized-local, and explicit-move rules all bind at the declaration site.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_pattern.cpp`. On failure it does the following,
without any silent fallback: emits type_no_inference, type_unsized_local, type_mismatch, and type_implicit_conversion.

**Preconditions.** the enclosing declaration's lifetime scope covers the annotation.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(initializer size).

**Failure paths.** emits type_no_inference, type_unsized_local, type_mismatch, and type_implicit_conversion.

**Evidence.** no-inference and conversion tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits type_no_inference, type_unsized_local, type_mismatch, and type_implicit_conversion. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits type_no_inference, type_unsized_local, type_mismatch, and type_implicit_conversion.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the enclosing declaration's lifetime scope covers the annotation.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the enclosing declaration's lifetime scope covers the annotation.

