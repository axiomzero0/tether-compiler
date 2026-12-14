# LINT-106

Validates a merged configuration tree and fills the typed Config.

Source: `tools/cep_lint/src/config.cpp`. Domain: `LINT`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Validates a merged configuration tree and fills the typed Config.

The engine reads only typed data; validation failures must surface as bootstrap codes 4 through 8 (50.4).

**Inputs and outputs.** The contract comes from the source comment block of
`tools/cep_lint/src/config.cpp`. On failure it does the following,
without any silent fallback: returns false with the first bootstrap failure.

**Preconditions.** the tree came from parse_json.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(tree size) plus regex compiles.

**Failure paths.** returns false with the first bootstrap failure.

**Evidence.** bootstrap scenarios; the live configuration validates clean; CEP:ID: LINT-106

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns false with the first bootstrap failure. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns false with the first bootstrap failure.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the tree came from parse_json.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the tree came from parse_json.

