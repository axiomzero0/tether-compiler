# TEST-1

Runs parse, typecheck, borrowcheck, and TIR build over the case source and returns the module.

Source: `tests/unit/ir/tir_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Runs parse, typecheck, borrowcheck, and TIR build over the case source and returns the module.

Every case must observe the TIR exactly as the driver produces it, with every earlier stage asserted clean first.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/ir/tir_test.cpp`. On failure it does the following,
without any silent fallback: any stage diagnostic aborts through the assert contract after printing what was seen.

**Preconditions.** the parser and builder outlive the returned module through the owned unique pointers.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline pass over a small source.

**Failure paths.** any stage diagnostic aborts through the assert contract after printing what was seen.

**Evidence.** used by every case in tir_cases.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** any stage diagnostic aborts through the assert contract after printing what was seen. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   any stage diagnostic aborts through the assert contract after printing what was seen.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the parser and builder outlive the returned module through the owned unique pointers.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the parser and builder outlive the returned module through the owned unique pointers.

