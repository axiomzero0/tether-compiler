# DRIVER-102

Runs the pipeline over the input files and prints sorted diagnostics with their file paths.

Source: `cold/driver/driver.cpp`. Domain: `DRIVER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Runs the pipeline over the input files and prints sorted diagnostics with their file paths.

The CLI entry needs file I/O with explicit io_error mapping and per-file diagnostic attribution.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/driver/driver.cpp`. On failure it does the following,
without any silent fallback: returns io_error or capacity for load failures; diagnostics map through run_program_pipeline.

**Preconditions.** the input paths name regular files.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(total file size) plus pipeline cost.

**Failure paths.** returns io_error or capacity for load failures; diagnostics map through run_program_pipeline.

**Evidence.** conformance file cases.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns io_error or capacity for load failures; diagnostics map through run_program_pipeline. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns io_error or capacity for load failures; diagnostics map through run_program_pipeline.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the input paths name regular files.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the input paths name regular files.

