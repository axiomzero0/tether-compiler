# TEST-420

proves multi-file compilation end to end through the real driver: two input files form one program, the pub-plus-import call resolves, and the merged IR carries both files' symbols.

Source: `tests/conformance/conformance_main.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves multi-file compilation end to end through the real driver: two input files form one program, the pub-plus-import call resolves, and the merged IR carries both files' symbols.

multi-file is the 0.1 compilation mode for any program that spans sources (TTH-002 sections 2.3 and 13.2); the driver rows pin the CLI contract the unit tests cannot reach.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a nonzero exit, a missing symbol from either file, or a wrong exit code aborts through the assert contract.

**Preconditions.** the lib file is listed before the main file; the merged output is one textual IR module.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two file writes plus one full pipeline run plus one output read.

**Failure paths.** a nonzero exit, a missing symbol from either file, or a wrong exit code aborts through the assert contract.

**Evidence.** define i32 @add and define i32 @run in the emitted IR under a fresh /tmp root.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a nonzero exit, a missing symbol from either file, or a wrong exit code aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a nonzero exit, a missing symbol from either file, or a wrong exit code aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the lib file is listed before the main file; the merged output is one textual IR module.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the lib file is listed before the main file; the merged output is one textual IR module.

