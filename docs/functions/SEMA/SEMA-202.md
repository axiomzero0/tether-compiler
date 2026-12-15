# SEMA-202

Applies the TTH-015 explicit conversion rules for one method call shape.

Source: `cold/sema/typecheck_convert.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Applies the TTH-015 explicit conversion rules for one method call shape.

from is lossless, try_from is fallible, trunc/wrap/saturate are narrowing, round is float-to-int.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_convert.cpp`. On failure it does the following,
without any silent fallback: emits type_mismatch for forbidden source/target combinations.

**Preconditions.** both operands are canonical scalar types.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1).

**Failure paths.** emits type_mismatch for forbidden source/target combinations.

**Evidence.** conversion tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits type_mismatch for forbidden source/target combinations. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits type_mismatch for forbidden source/target combinations.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: both operands are canonical scalar types.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: both operands are canonical scalar types.

