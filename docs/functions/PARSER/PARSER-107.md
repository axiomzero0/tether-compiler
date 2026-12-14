# PARSER-107

Parses enum declarations with payload-bearing variants and optional explicit discriminants.

Source: `hot/parser/parser_decls_types.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses enum declarations with payload-bearing variants and optional explicit discriminants.

Variant tables drive match exhaustiveness (TTH-016), so payloads and discriminants must survive parsing intact.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_types.cpp`. On failure it does the following,
without any silent fallback: a malformed variant emits parse_expected_token and keeps the partially filled variant; a missing brace emits parse_missing_block_brace.

**Preconditions.** discriminants are non-negative integer literals in 0.1.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(variants + payload types).

**Failure paths.** a malformed variant emits parse_expected_token and keeps the partially filled variant; a missing brace emits parse_missing_block_brace.

**Evidence.** enum-decl case in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a malformed variant emits parse_expected_token and keeps the partially filled variant; a missing brace emits parse_missing_block_brace. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a malformed variant emits parse_expected_token and keeps the partially filled variant; a missing brace emits parse_missing_block_brace.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: discriminants are non-negative integer literals in 0.1.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: discriminants are non-negative integer literals in 0.1.

