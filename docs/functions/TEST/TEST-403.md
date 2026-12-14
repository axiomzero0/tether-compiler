# TEST-403

proves the Profile B artifact contract (TTH-006 section 4.2): a contracted program compiles and the obligations directory holds manifest.json with the obligation of record plus the bounded query file.

Source: `tests/conformance/conformance_main.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves the Profile B artifact contract (TTH-006 section 4.2): a contracted program compiles and the obligations directory holds manifest.json with the obligation of record plus the bounded query file.

Profile B reports generated obligations as retainable artifacts; the on-disk manifest and query, not stdout, are the observable evidence this harness checks.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a nonzero exit, a missing manifest.json, a missing obligation record, or a missing query file aborts through the assert contract.

**Preconditions.** the obligations directory is written before emission continues; the payload text of record is the raw source slice of the requires clause.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline run plus three file reads.

**Failure paths.** a nonzero exit, a missing manifest.json, a missing obligation record, or a missing query file aborts through the assert contract.

**Evidence.** tether.obl.bump.ensures.1 and bump.ensures.1.smt2 under a fresh /tmp root.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a nonzero exit, a missing manifest.json, a missing obligation record, or a missing query file aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a nonzero exit, a missing manifest.json, a missing obligation record, or a missing query file aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the obligations directory is written before emission continues; the payload text of record is the raw source slice of the requires clause.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the obligations directory is written before emission continues; the payload text of record is the raw source slice of the requires clause.

