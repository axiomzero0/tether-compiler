# SEMA-303

Types while loops, infinite loops, for loops, break, and continue.

Source: `cold/sema/typecheck_expr.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Types while loops, infinite loops, for loops, break, and continue.

Loop conditions must be bool and for patterns bind the element type of the iterable.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_expr.cpp`. On failure it does the following,
without any silent fallback: emits type_mismatch for bad conditions, non-iterables, and stray break/continue.

**Preconditions.** parser filled lhs/body; for loops carry bind_pattern.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(body).

**Failure paths.** emits type_mismatch for bad conditions, non-iterables, and stray break/continue.

**Evidence.** loop tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits type_mismatch for bad conditions, non-iterables, and stray break/continue. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits type_mismatch for bad conditions, non-iterables, and stray break/continue.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: parser filled lhs/body; for loops carry bind_pattern.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: parser filled lhs/body; for loops carry bind_pattern.

