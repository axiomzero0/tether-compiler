# PARSER-243-pattern-is-irrefutable

Reports whether a pattern admits at least one value of its type (irrefutability for let bindings).

Source: `hot/parser/parser_pattern_fields.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Reports whether a pattern admits at least one value of its type (irrefutability for let bindings).

let bindings must reject refutable patterns, so classification walks the same closed kind set the pattern parsers produce.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_pattern_fields.cpp`. On failure it does the following,
without any silent fallback: none; pure classification.

**Preconditions.** or-patterns are irrefutable when either side is; nested fields must all be irrefutable.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(pattern size).

**Failure paths.** none; pure classification.

**Evidence.** let-with-pattern cases in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** none; pure classification. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   none; pure classification.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: or-patterns are irrefutable when either side is; nested fields must all be irrefutable.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: or-patterns are irrefutable when either side is; nested fields must all be irrefutable.

