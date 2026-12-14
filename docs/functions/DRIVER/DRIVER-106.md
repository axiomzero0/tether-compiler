# DRIVER-106

In-memory entry that owns a sink and prints diagnostics like the file path does.

Source: `cold/driver/driver.cpp`. Domain: `DRIVER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

In-memory entry that owns a sink and prints diagnostics like the file path does.

gives the CLI-shaped diagnostic printing to sources that never touch the filesystem.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/driver/driver.cpp`. On failure it does the following,
without any silent fallback: stage failures return diagnostics after printing the sorted sink records.

**Preconditions.** the source view outlives the call.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** pipeline cost plus one diagnostic print pass.

**Failure paths.** stage failures return diagnostics after printing the sorted sink records.

**Evidence.** the conformance in-memory cases pin the shared pipeline and exit codes.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** stage failures return diagnostics after printing the sorted sink records. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   stage failures return diagnostics after printing the sorted sink records.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the source view outlives the call.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the source view outlives the call.

