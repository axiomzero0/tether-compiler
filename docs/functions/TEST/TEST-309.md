# TEST-309

proves a three-arm match lowers to an icmp comparison chain and that every block terminates, as witnessed by module verification acceptance.

Source: `tests/unit/codegen/codegen_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves a three-arm match lowers to an icmp comparison chain and that every block terminates, as witnessed by module verification acceptance.

the match chain must test arm literals in order (TTH-016) and the LLVM verifier only accepts a module whose blocks are terminated.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/codegen/codegen_test.cpp`. On failure it does the following,
without any silent fallback: the case fails when the run does not verify or the icmp chain is missing.

**Preconditions.** matching on a parameter keeps the comparisons live at O0.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline run plus one file read.

**Failure paths.** the case fails when the run does not verify or the icmp chain is missing.

**Evidence.** TTH-016 match lowering; verifier acceptance is the termination proof.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the case fails when the run does not verify or the icmp chain is missing. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the case fails when the run does not verify or the icmp chain is missing.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: matching on a parameter keeps the comparisons live at O0.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: matching on a parameter keeps the comparisons live at O0.

