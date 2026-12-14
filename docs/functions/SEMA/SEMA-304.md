# SEMA-304

Types struct literals: every declared field exactly once, by name or tuple position.

Source: `cold/sema/typecheck_expr.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Types struct literals: every declared field exactly once, by name or tuple position.

No shorthand and no defaulting; missing, unknown, or repeated fields are hard errors.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_expr.cpp`. On failure it does the following,
without any silent fallback: emits type_mismatch and name_undefined for field errors.

**Preconditions.** field arguments arrive as plain value expressions (tuple structs) or assign-shaped name/value pairs.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(fields x supplied fields).

**Failure paths.** emits type_mismatch and name_undefined for field errors.

**Evidence.** struct literal tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits type_mismatch and name_undefined for field errors. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits type_mismatch and name_undefined for field errors.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: field arguments arrive as plain value expressions (tuple structs) or assign-shaped name/value pairs.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: field arguments arrive as plain value expressions (tuple structs) or assign-shaped name/value pairs.

