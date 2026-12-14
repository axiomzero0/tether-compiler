# PARSER-241-parse-pattern-endpoint

Parses a range or literal pattern endpoint: optionally negated literals and constant paths.

Source: `hot/parser/parser_pattern_fields.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses a range or literal pattern endpoint: optionally negated literals and constant paths.

range endpoints accept exactly the literal and constant-path forms the exhaustiveness checker can evaluate, so uncheckable endpoints are rejected at parse time.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_pattern_fields.cpp`. On failure it does the following,
without any silent fallback: an unknown start emits parse_invalid_pattern and returns null without consuming.

**Preconditions.** negative endpoints keep the absolute value in integer_value with is_negative set.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(endpoint tokens).

**Failure paths.** an unknown start emits parse_invalid_pattern and returns null without consuming.

**Evidence.** range-pattern cases in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** an unknown start emits parse_invalid_pattern and returns null without consuming. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   an unknown start emits parse_invalid_pattern and returns null without consuming.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: negative endpoints keep the absolute value in integer_value with is_negative set.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: negative endpoints keep the absolute value in integer_value with is_negative set.

