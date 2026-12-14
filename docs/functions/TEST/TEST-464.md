# TEST-464

Proves `*p = v` lowers end to end: the address-of demotes the binding to a cell, the assignment stores through the pointer, and the tail-position deref loads it back.

Source: `tests/conformance/conformance_rows4.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Proves `*p = v` lowers end to end: the address-of demotes the binding to a cell, the assignment stores through the pointer, and the tail-position deref loads it back.

Raw-pointer stores failed with lower_unsupported_construct while loads lowered — the assignment lowering handled only binding and field targets, so the deref target fell into the unsupported gate. The row pins the store through the pointer AND the diverging tail block in one program.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_rows4.cpp`. On failure it does the following,
without any silent fallback: a missing store or load, or a failed compile, aborts through the assert contract.

**Preconditions.** the demotion store (cell materialization) plus the pointer store both appear in the module.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline run plus substring counts.

**Failure paths.** a missing store or load, or a failed compile, aborts through the assert contract.

**Evidence.** the store and load sites of the emitted module.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing store or load, or a failed compile, aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing store or load, or a failed compile, aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the demotion store (cell materialization) plus the pointer store both appear in the module.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the demotion store (cell materialization) plus the pointer store both appear in the module.

