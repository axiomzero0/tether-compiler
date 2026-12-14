# DRIVER-105

Loads every input file into memory in input order; file ids are the resulting positions.

Source: `cold/driver/driver.cpp`. Domain: `DRIVER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Loads every input file into memory in input order; file ids are the resulting positions.

Multi-file programs load once, up front, so the pipeline sees a complete program and every diagnostic carries the right file identity.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/driver/driver.cpp`. On failure it does the following,
without any silent fallback: returns unexpected(io_error) for unreadable input and unexpected(capacity) for files beyond k_max_source_bytes.

**Preconditions.** input paths name regular files within k_max_input_files.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(total file size).

**Failure paths.** returns unexpected(io_error) for unreadable input and unexpected(capacity) for files beyond k_max_source_bytes.

**Evidence.** conformance file cases including the multi-file rows.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns unexpected(io_error) for unreadable input and unexpected(capacity) for files beyond k_max_source_bytes. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns unexpected(io_error) for unreadable input and unexpected(capacity) for files beyond k_max_source_bytes.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: input paths name regular files within k_max_input_files.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: input paths name regular files within k_max_input_files.

