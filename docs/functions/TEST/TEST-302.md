# TEST-302

proves the checked-add panic edge survives O0, O2, and O3 with an equal tether_panic occurrence count.

Source: `tests/unit/codegen/codegen_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves the checked-add panic edge survives O0, O2, and O3 with an equal tether_panic occurrence count.

TTH-005 amendment 6 keeps memory safety in the frontend and makes LLVM optimization correctness a backend requirement: no level may drop the observable panic edge of checked arithmetic.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/codegen/codegen_test.cpp`. On failure it does the following,
without any silent fallback: the case fails when any level loses the panic call or the counts differ across levels.

**Preconditions.** the externally visible add function keeps its checked edge at every level.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** three pipeline runs plus three file reads.

**Failure paths.** the case fails when any level loses the panic call or the counts differ across levels.

**Evidence.** TTH-005 amendments 5 and 6.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the case fails when any level loses the panic call or the counts differ across levels. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the case fails when any level loses the panic call or the counts differ across levels.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the externally visible add function keeps its checked edge at every level.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the externally visible add function keeps its checked edge at every level.

