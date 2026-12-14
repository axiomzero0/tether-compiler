# SEMA-404

Checks a block: opens its statements in order, then evaluates the tail expression; a block with no tail expression is unit unless its final statement is a return, in which case it is never.

Source: `cold/sema/typecheck_pattern.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Checks a block: opens its statements in order, then evaluates the tail expression; a block with no tail expression is unit unless its final statement is a return, in which case it is never.

Block value semantics come from the final expression, and a return-terminated block never falls through, so it must satisfy any expected return type (typing it unit made tail-position `unsafe { return x; }` fail unless dead code followed).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_pattern.cpp`. On failure it does the following,
without any silent fallback: emits the diagnostics of each contained statement or expression.

**Preconditions.** the caller pushed a scope for statement contexts.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(block contents).

**Failure paths.** emits the diagnostics of each contained statement or expression.

**Evidence.** block value tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits the diagnostics of each contained statement or expression. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits the diagnostics of each contained statement or expression.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the caller pushed a scope for statement contexts.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the caller pushed a scope for statement contexts.

