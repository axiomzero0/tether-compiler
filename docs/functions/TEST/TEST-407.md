# TEST-407

proves the honest generation contract: a violated contract (ensures result >= 1_u32 over a body returning 0_u32) still exits zero under Profile B because generation is not discharge, and the manifest records the obligation the harness will classify SAT.

Source: `tests/conformance/conformance_main.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves the honest generation contract: a violated contract (ensures result >= 1_u32 over a body returning 0_u32) still exits zero under Profile B because generation is not discharge, and the manifest records the obligation the harness will classify SAT.

TTH-006 keeps the compiler and the proof harness separate; the compiler must never claim a verdict it cannot know, so this row pins generation-only behavior and the case name documents the violation.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a nonzero exit or a manifest without tether.obl.guarded.ensures.1 aborts through the assert contract.

**Preconditions.** the gate trusts verdicts by design, so violation detection belongs to the external harness, not to generation.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline run plus one file read.

**Failure paths.** a nonzero exit or a manifest without tether.obl.guarded.ensures.1 aborts through the assert contract.

**Evidence.** tether.obl.guarded.ensures.1 with payload "result >= 1_u32" in the on-disk manifest.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a nonzero exit or a manifest without tether.obl.guarded.ensures.1 aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a nonzero exit or a manifest without tether.obl.guarded.ensures.1 aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the gate trusts verdicts by design, so violation detection belongs to the external harness, not to generation.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the gate trusts verdicts by design, so violation detection belongs to the external harness, not to generation.

