# SEMA-312

Checks one statement and dispatches by node kind.

Source: `cold/sema/typecheck_pattern.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Checks one statement and dispatches by node kind.

Statements are the only non-expression body forms; expression-kind statements flow through the same expression checker so effects and unused-value rules still apply.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_pattern.cpp`. On failure it does the following,
without any silent fallback: emits the diagnostics of the dispatched form.

**Preconditions.** statement nodes are var/const/static declarations, defer, blocks, or expression-shaped nodes (the parser lowers `expr;` to the expression node itself).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(statement size).

**Failure paths.** emits the diagnostics of the dispatched form.

**Evidence.** statement tests across typecheck and borrow suites.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits the diagnostics of the dispatched form. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits the diagnostics of the dispatched form.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: statement nodes are var/const/static declarations, defer, blocks, or expression-shaped nodes (the parser lowers `expr;` to the expression node itself).
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: statement nodes are var/const/static declarations, defer, blocks, or expression-shaped nodes (the parser lowers `expr;` to the expression node itself).

