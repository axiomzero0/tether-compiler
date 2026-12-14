# SEMA-305

Types closure expressions with explicit capture modes and one optionally annotated parameter.

Source: `cold/sema/typecheck_expr.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Types closure expressions with explicit capture modes and one optionally annotated parameter.

Captures are declared explicitly; copy captures require copyable types and parameters need annotations.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_expr.cpp`. On failure it does the following,
without any silent fallback: emits name_undefined for unknown captures, type_mismatch for non-copyable copy captures, and type_no_inference for unannotated parameters.

**Preconditions.** body is a Block; bind_pattern and as_type carry the single parameter when present.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(captures + body).

**Failure paths.** emits name_undefined for unknown captures, type_mismatch for non-copyable copy captures, and type_no_inference for unannotated parameters.

**Evidence.** closure tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits name_undefined for unknown captures, type_mismatch for non-copyable copy captures, and type_no_inference for unannotated parameters. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits name_undefined for unknown captures, type_mismatch for non-copyable copy captures, and type_no_inference for unannotated parameters.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: body is a Block; bind_pattern and as_type carry the single parameter when present.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: body is a Block; bind_pattern and as_type carry the single parameter when present.

