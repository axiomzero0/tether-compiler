# DRIVER-104

Parses the CLI arguments and maps the driver result to the process exit status.

Source: `cold/driver/main.cpp`. Domain: `DRIVER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses the CLI arguments and maps the driver result to the process exit status.

driver exit codes become the process exit status only here.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/driver/main.cpp`. On failure it does the following,
without any silent fallback: a usage parse prints the option summary and returns the parsed error code.

**Preconditions.** argv points to the process command line.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** constant beyond the pipeline.

**Failure paths.** a usage parse prints the option summary and returns the parsed error code.

**Evidence.** conformance usage and version cases.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a usage parse prints the option summary and returns the parsed error code. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a usage parse prints the option summary and returns the parsed error code.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: argv points to the process command line.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: argv points to the process command line.

