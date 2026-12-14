# TEST-402

proves the golden hello.tth fixture compiles end to end from disk and its IR carries the expected lowering shapes.

Source: `tests/conformance/conformance_main.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves the golden hello.tth fixture compiles end to end from disk and its IR carries the expected lowering shapes.

the fixture is the reference accept case: parameters, checked add, let mut assignment, an if/else join value, a three-arm match, and explicit return must all survive the real pipeline.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: the case fails on any nonzero exit, any diagnostic, or a missing IR pattern.

**Preconditions.** the emitted textual IR is written to the working directory.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline run plus one file read.

**Failure paths.** the case fails on any nonzero exit, any diagnostic, or a missing IR pattern.

**Evidence.** golden fixture tests/golden/fixtures/hello.tth.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the case fails on any nonzero exit, any diagnostic, or a missing IR pattern. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the case fails on any nonzero exit, any diagnostic, or a missing IR pattern.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the emitted textual IR is written to the working directory.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the emitted textual IR is written to the working directory.

