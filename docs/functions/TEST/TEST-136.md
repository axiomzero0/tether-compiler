# TEST-136

runs every cross-file program row in table order and prints a pass line plus summary.

Source: `tests/unit/sema/multifile_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

runs every cross-file program row in table order and prints a pass line plus summary.

stable per-row output shows exactly which cross-file rules hold.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/multifile_test.cpp`. On failure it does the following,
without any silent fallback: a failing assert aborts the binary, so the failing row never prints pass.

**Preconditions.** rows are independent and order-safe within kProgramCases.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** linear in the row table.

**Failure paths.** a failing assert aborts the binary, so the failing row never prints pass.

**Evidence.** the printed pass lines and the zero exit are the run evidence.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a failing assert aborts the binary, so the failing row never prints pass. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a failing assert aborts the binary, so the failing row never prints pass.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: rows are independent and order-safe within kProgramCases.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: rows are independent and order-safe within kProgramCases.

