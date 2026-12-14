# TEST-427

proves a continue inside a counted loop lands in the latch block so the emitted IR carries exactly one plain counter add that runs on both the continue and natural back edges.

Source: `tests/conformance/conformance_main.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves a continue inside a counted loop lands in the latch block so the emitted IR carries exactly one plain counter add that runs on both the continue and natural back edges.

a continue that jumped straight to the header would skip the counter increment and loop forever (review finding A1); the latch contract makes the increment the only plain add, so the count pins the shape textually.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a nonzero exit, any diagnostic, or a plain-add count other than one aborts through the assert contract.

**Preconditions.** the body's total accumulates through the checked add intrinsic, so plain add sites are counter advances only.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline run plus one file read plus one substring count.

**Failure paths.** a nonzero exit, any diagnostic, or a plain-add count other than one aborts through the assert contract.

**Evidence.** exactly one plain "add i32" line in the emitted IR of this fixture.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a nonzero exit, any diagnostic, or a plain-add count other than one aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a nonzero exit, any diagnostic, or a plain-add count other than one aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the body's total accumulates through the checked add intrinsic, so plain add sites are counter advances only.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the body's total accumulates through the checked add intrinsic, so plain add sites are counter advances only.

