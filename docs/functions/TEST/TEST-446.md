# TEST-446

proves the bare-integer counted loop compiles end to end: for i in 5_u32 iterates 0..5 with a counter cell and the standard header test.

Source: `tests/conformance/conformance_rows2.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves the bare-integer counted loop compiles end to end: for i in 5_u32 iterates 0..5 with a counter cell and the standard header test.

the bare-bound reading (0..bound) is the one loop form with no explicit endpoints; the row pins that the synthesized zero start still yields a verified module.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_rows2.cpp`. On failure it does the following,
without any silent fallback: a nonzero exit, any diagnostic, or a missing unsigned header test aborts through the assert contract.

**Preconditions.** the header tests counter < bound exclusively.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline run plus one file read.

**Failure paths.** a nonzero exit, any diagnostic, or a missing unsigned header test aborts through the assert contract.

**Evidence.** an icmp ult against the bound in the emitted IR of this fixture.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a nonzero exit, any diagnostic, or a missing unsigned header test aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a nonzero exit, any diagnostic, or a missing unsigned header test aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the header tests counter < bound exclusively.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the header tests counter < bound exclusively.

