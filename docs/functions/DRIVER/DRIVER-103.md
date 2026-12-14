# DRIVER-103

Reads the input files and runs the program pipeline with the caller-supplied diagnostic sink.

Source: `cold/driver/driver.cpp`. Domain: `DRIVER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Reads the input files and runs the program pipeline with the caller-supplied diagnostic sink.

programmatic callers own diagnostic routing; only the CLI entry prints to stderr.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/driver/driver.cpp`. On failure it does the following,
without any silent fallback: io_error on unreadable input; capacity when a file exceeds k_max_source_bytes.

**Preconditions.** the input paths name regular files; the caller's sink outlives the call.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(total file size) plus pipeline cost.

**Failure paths.** io_error on unreadable input; capacity when a file exceeds k_max_source_bytes.

**Evidence.** the conformance file cases pin the shared pipeline and exit codes.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** io_error on unreadable input; capacity when a file exceeds k_max_source_bytes. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   io_error on unreadable input; capacity when a file exceeds k_max_source_bytes.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the input paths name regular files; the caller's sink outlives the call.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the input paths name regular files; the caller's sink outlives the call.

