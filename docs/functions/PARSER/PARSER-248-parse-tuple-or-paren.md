# PARSER-248-parse-tuple-or-paren

Parses `()`, `(expr)`, or `(a, b, ...)` into a unit literal, the inner expression, or a tuple.

Source: `hot/parser/parser_stmt.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses `()`, `(expr)`, or `(a, b, ...)` into a unit literal, the inner expression, or a tuple.

one form covers unit, parenthesized, and tuple expressions so the delimiter handling exists exactly once.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_stmt.cpp`. On failure it does the following,
without any silent fallback: a missing closing paren emits parse_expected_token.

**Preconditions.** unit is encoded as literal base kLiteralBaseUnit.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(elements).

**Failure paths.** a missing closing paren emits parse_expected_token.

**Evidence.** tuple and unit cases in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing closing paren emits parse_expected_token. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing closing paren emits parse_expected_token.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: unit is encoded as literal base kLiteralBaseUnit.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: unit is encoded as literal base kLiteralBaseUnit.

