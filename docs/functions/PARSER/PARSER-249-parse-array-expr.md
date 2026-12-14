# PARSER-249-parse-array-expr

Parses `[a, b, ...]` array expressions with optional trailing commas.

Source: `hot/parser/parser_stmt.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses `[a, b, ...]` array expressions with optional trailing commas.

array expressions share the bracket-delimited list shape of the aggregate grammar, and repeat syntax is rejected as a malformed element.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_stmt.cpp`. On failure it does the following,
without any silent fallback: a missing closing bracket emits parse_expected_token.

**Preconditions.** repeat syntax (`[e; n]`) is not in the 0.1 grammar and is rejected as a malformed element.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(elements).

**Failure paths.** a missing closing bracket emits parse_expected_token.

**Evidence.** array-expression case in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing closing bracket emits parse_expected_token. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing closing bracket emits parse_expected_token.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: repeat syntax (`[e; n]`) is not in the 0.1 grammar and is rejected as a malformed element.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: repeat syntax (`[e; n]`) is not in the 0.1 grammar and is rejected as a malformed element.

