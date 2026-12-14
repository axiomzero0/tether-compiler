# TEST-301

proves byte-identical emission determinism for repeated runs at O0 and at O2.

Source: `tests/unit/codegen/codegen_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves byte-identical emission determinism for repeated runs at O0 and at O2.

TTH-005 amendment 1 requires deterministic compiler artifacts; identical inputs must produce identical bytes at every level.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/codegen/codegen_test.cpp`. On failure it does the following,
without any silent fallback: the case fails when two same-level emissions differ by any byte.

**Preconditions.** emission writes whole files that can be compared bytewise.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** four pipeline runs plus two file reads.

**Failure paths.** the case fails when two same-level emissions differ by any byte.

**Evidence.** determinism requirement of the build configuration chapter.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the case fails when two same-level emissions differ by any byte. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the case fails when two same-level emissions differ by any byte.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: emission writes whole files that can be compared bytewise.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: emission writes whole files that can be compared bytewise.

