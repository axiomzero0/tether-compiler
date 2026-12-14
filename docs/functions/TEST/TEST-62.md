# TEST-62

proves the artifact round trip: write_manifest lands manifest.json and the query file, and the verdict file round-trips through load_verdicts and load_authorized_assumptions before the gate passes.

Source: `tests/unit/verify/verify_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves the artifact round trip: write_manifest lands manifest.json and the query file, and the verdict file round-trips through load_verdicts and load_authorized_assumptions before the gate passes.

Profile C evidence is exactly these files; the happy path must hold end to end under a unique /tmp root that the case removes afterwards.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/verify/verify_test.cpp`. On failure it does the following,
without any silent fallback: any io assert, a wrong loaded record, or a failing gate aborts through the assert contract.

**Preconditions.** write_manifest creates its own root; the verdict file uses the documented line format.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two small file writes plus two file reads plus one gate run.

**Failure paths.** any io assert, a wrong loaded record, or a failing gate aborts through the assert contract.

**Evidence.** manifest.json, demo.ensures.1.smt2, and the proven/authorized verdict file.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** any io assert, a wrong loaded record, or a failing gate aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   any io assert, a wrong loaded record, or a failing gate aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: write_manifest creates its own root; the verdict file uses the documented line format.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: write_manifest creates its own root; the verdict file uses the documented line format.

