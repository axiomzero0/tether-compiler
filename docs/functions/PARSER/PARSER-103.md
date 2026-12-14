# PARSER-103

Dispatches one attributed, visibility-prefixed item to its declaration parser.

Source: `hot/parser/parser_decls.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Dispatches one attributed, visibility-prefixed item to its declaration parser.

The item keyword is the single decision point of the compilation-unit and mod-body loops.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls.cpp`. On failure it does the following,
without any silent fallback: returns null for a token that cannot start an item without emitting anything; the caller emits parse_expected_token and recovers.

**Preconditions.** attributes and visibility were consumed by the caller; `unsafe` prefixes are resolved here for fn/trait/impl.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) dispatch plus the chosen item's grammar cost.

**Failure paths.** returns null for a token that cannot start an item without emitting anything; the caller emits parse_expected_token and recovers.

**Evidence.** every declaration case in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns null for a token that cannot start an item without emitting anything; the caller emits parse_expected_token and recovers. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns null for a token that cannot start an item without emitting anything; the caller emits parse_expected_token and recovers.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: attributes and visibility were consumed by the caller; `unsafe` prefixes are resolved here for fn/trait/impl.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: attributes and visibility were consumed by the caller; `unsafe` prefixes are resolved here for fn/trait/impl.

