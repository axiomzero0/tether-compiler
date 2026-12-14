# TEST-118

proves the unit header shape: module and import declarations land in the Module header fields with exact joined path text, and a headerless unit keeps zero paths.

Source: `tests/unit/parser/parser_module_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves the unit header shape: module and import declarations land in the Module header fields with exact joined path text, and a headerless unit keeps zero paths.

cross-file resolution keys on module_path_id and the imports array; their text fidelity is the parse contract (TTH-002 section 13.2).

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/parser/parser_module_test.cpp`. On failure it does the following,
without any silent fallback: a lost path id, wrong joined text, or a smuggled header form aborts via assert.

**Preconditions.** one parse per session; the parser interner resolves path text for exact-text checks.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** three small-fixture parses.

**Failure paths.** a lost path id, wrong joined text, or a smuggled header form aborts via assert.

**Evidence.** the assertions below; listed in kModuleCases and run by main().

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a lost path id, wrong joined text, or a smuggled header form aborts via assert. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a lost path id, wrong joined text, or a smuggled header form aborts via assert.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: one parse per session; the parser interner resolves path text for exact-text checks.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: one parse per session; the parser interner resolves path text for exact-text checks.

