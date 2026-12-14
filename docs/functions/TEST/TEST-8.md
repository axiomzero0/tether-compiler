# TEST-8

A literal-arm match lowers to a terminated scrutinee block branching into the first arm test, cmp_eq comparisons per literal arm, a reachable wildcard body, and a final chain block ending in unreachable.

Source: `tests/unit/ir/tir_cases.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

A literal-arm match lowers to a terminated scrutinee block branching into the first arm test, cmp_eq comparisons per literal arm, a reachable wildcard body, and a final chain block ending in unreachable.

Match lowering is a decision chain of terminated blocks with a reachable wildcard body.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/ir/tir_cases.cpp`. On failure it does the following,
without any silent fallback: a failed assert aborts the binary before the case's pass line prints.

**Preconditions.** exactly one block ends in unreachable and the wildcard body is a branch target.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline pass over a six-line match source.

**Failure paths.** a failed assert aborts the binary before the case's pass line prints.

**Evidence.** the pass line "match_decision_chain" printed by this program's main.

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
   produces it; the source's own assumption record is: exactly one block ends in unreachable and the wildcard body is a branch target.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: exactly one block ends in unreachable and the wildcard body is a branch target.

