# DRIVER-100

Runs the full pipeline over the program's compilation units with one shared arena, one shared interner, and one diagnostic sink.

Source: `cold/driver/driver.cpp`. Domain: `DRIVER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Runs the full pipeline over the program's compilation units with one shared arena, one shared interner, and one diagnostic sink.

Every entry point (file run, in-memory run, tests) shares exactly one deterministic stage order; multi-file programs parse with file ids and resolve cross-file through one interner space (TTH-002 sections 2.3 and 3.3).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/driver/driver.cpp`. On failure it does the following,
without any silent fallback: returns the mapped exit code; stops after the requested stage with a stage summary on stdout.

**Preconditions.** source bytes are valid UTF-8 within limits; the caller owns the sink lifetime.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** sum of stage costs; one arena sized from the total source length.

**Failure paths.** returns the mapped exit code; stops after the requested stage with a stage summary on stdout.

**Evidence.** conformance suite end to end including the multi-file rows.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns the mapped exit code; stops after the requested stage with a stage summary on stdout. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns the mapped exit code; stops after the requested stage with a stage summary on stdout.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: source bytes are valid UTF-8 within limits; the caller owns the sink lifetime.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: source bytes are valid UTF-8 within limits; the caller owns the sink lifetime.

