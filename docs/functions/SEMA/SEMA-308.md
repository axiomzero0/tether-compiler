# SEMA-308

Types one expression by dispatching on its node kind.

Source: `cold/sema/typecheck_expr.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Types one expression by dispatching on its node kind.

The dispatcher is the single entry every statement, block, and arm funnels through.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_expr.cpp`. On failure it does the following,
without any silent fallback: emits the diagnostics of the dispatched form; unknown kinds yield the error type.

**Preconditions.** expected may be null; no type is ever synthesized from context beyond declared annotations.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(expression size).

**Failure paths.** emits the diagnostics of the dispatched form; unknown kinds yield the error type.

**Evidence.** expression tests across the suite.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits the diagnostics of the dispatched form; unknown kinds yield the error type. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits the diagnostics of the dispatched form; unknown kinds yield the error type.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: expected may be null; no type is ever synthesized from context beyond declared annotations.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: expected may be null; no type is ever synthesized from context beyond declared annotations.

