# TEST-310

proves an empty output path with IR-text emission maps to ExitCode::io_error.

Source: `tests/unit/codegen/codegen_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves an empty output path with IR-text emission maps to ExitCode::io_error.

the driver writes IR text through fopen on options.output_path; an empty path cannot be opened, so the run must fail with the I/O exit code instead of succeeding silently.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/codegen/codegen_test.cpp`. On failure it does the following,
without any silent fallback: the case fails when the empty-path run returns any other exit code.

**Preconditions.** fopen rejects the empty path on the host.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline run.

**Failure paths.** the case fails when the empty-path run returns any other exit code.

**Evidence.** cold/driver/driver.cpp run_pipeline IR-text branch.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the case fails when the empty-path run returns any other exit code. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the case fails when the empty-path run returns any other exit code.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: fopen rejects the empty path on the host.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: fopen rejects the empty path on the host.

