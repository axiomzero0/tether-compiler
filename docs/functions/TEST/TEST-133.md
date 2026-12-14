# TEST-133

proves program-wide name uniqueness: two files declaring the same top-level name report name_duplicate on the second registration.

Source: `tests/unit/sema/multifile_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves program-wide name uniqueness: two files declaring the same top-level name report name_duplicate on the second registration.

one flat name space with per-file visibility gates requires unique top-level names pending the TTH-002-OQ-001 freeze.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/multifile_test.cpp`. On failure it does the following,
without any silent fallback: duplicate names resolving cleanly aborts via assert.

**Preconditions.** both declarations are plain functions with identical names.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two parses and one program check.

**Failure paths.** duplicate names resolving cleanly aborts via assert.

**Evidence.** the assertions below; listed in kProgramCases and run by main().

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** duplicate names resolving cleanly aborts via assert. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   duplicate names resolving cleanly aborts via assert.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: both declarations are plain functions with identical names.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: both declarations are plain functions with identical names.

