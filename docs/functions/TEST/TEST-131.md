# TEST-131

proves a pub declaration referenced without importing its module reports name_not_imported, and a non-pub target reports name_visibility even when imported.

Source: `tests/unit/sema/multifile_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves a pub declaration referenced without importing its module reports name_not_imported, and a non-pub target reports name_visibility even when imported.

imports are the only cross-module visibility channel; pub without import and private with import are the two boundary rejections.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/multifile_test.cpp`. On failure it does the following,
without any silent fallback: either boundary resolving cleanly, or a wrong diagnostic id, aborts via assert.

**Preconditions.** the defining files check first (no imports of their own).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** four parses and two program checks.

**Failure paths.** either boundary resolving cleanly, or a wrong diagnostic id, aborts via assert.

**Evidence.** the assertions below; listed in kProgramCases and run by main().

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** either boundary resolving cleanly, or a wrong diagnostic id, aborts via assert. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   either boundary resolving cleanly, or a wrong diagnostic id, aborts via assert.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the defining files check first (no imports of their own).
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the defining files check first (no imports of their own).

