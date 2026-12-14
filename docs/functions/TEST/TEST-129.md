# TEST-129

Reads one whole text file into a string.

Source: `tests/unit/verify/verify_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Reads one whole text file into a string.

manifest and query assertions read the on-disk artifacts the engine wrote, not in-memory copies.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/verify/verify_test.cpp`. On failure it does the following,
without any silent fallback: a missing file, a failed seek, or a short read aborts through the assert contract.

**Preconditions.** the file is a regular readable file.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(bytes).

**Failure paths.** a missing file, a failed seek, or a short read aborts through the assert contract.

**Evidence.** the write_manifest case of this program.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing file, a failed seek, or a short read aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing file, a failed seek, or a short read aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the file is a regular readable file.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the file is a regular readable file.

