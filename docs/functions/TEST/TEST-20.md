# TEST-20

A for loop over an integer range lowers to a counted loop: a counter cell, a cmp_lt header test against the upper bound, a pattern binding of the current index, and a wrapping counter increment on the back edge.

Source: `tests/unit/ir/tir_cases_loop.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

A for loop over an integer range lowers to a counted loop: a counter cell, a cmp_lt header test against the upper bound, a pattern binding of the current index, and a wrapping counter increment on the back edge.

The 0.1 counted-loop family needs no iterator trait (TTH-016-OQ-022); the endpoints come from the range expression and the counter advances by one per iteration.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/ir/tir_cases_loop.cpp`. On failure it does the following,
without any silent fallback: a failed assert aborts the binary before the case's pass line prints.

**Preconditions.** exclusive range; the body reads the bound index exactly once.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline pass over one counted loop.

**Failure paths.** a failed assert aborts the binary before the case's pass line prints.

**Evidence.** the pass line "for_counted_loop" printed by this program's main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a failed assert aborts the binary before the case's pass line prints. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a failed assert aborts the binary before the case's pass line prints.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: exclusive range; the body reads the bound index exactly once.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: exclusive range; the body reads the bound index exactly once.

