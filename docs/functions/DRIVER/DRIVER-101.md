# DRIVER-101

Parses command-line options into the pipeline configuration; every non-option argument becomes one input file of the program.

Source: `cold/driver/driver.cpp`. Domain: `DRIVER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses command-line options into the pipeline configuration; every non-option argument becomes one input file of the program.

One deterministic option grammar keeps CLI behavior testable (TTH-013 build configuration explicitness); multi-file programs are plain input lists (TTH-002 section 2.3).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/driver/driver.cpp`. On failure it does the following,
without any silent fallback: returns usage for unknown options, missing arguments, or unsupported emit modes.

**Preconditions.** argument count and values come from the process command line.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(arguments).

**Failure paths.** returns usage for unknown options, missing arguments, or unsupported emit modes.

**Evidence.** conformance usage cases.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns usage for unknown options, missing arguments, or unsupported emit modes. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns usage for unknown options, missing arguments, or unsupported emit modes.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: argument count and values come from the process command line.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: argument count and values come from the process command line.

