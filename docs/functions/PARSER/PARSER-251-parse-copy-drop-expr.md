# PARSER-251-parse-copy-drop-expr

Parses the `copy(expr)` and `drop(expr)` intrinsic forms.

Source: `hot/parser/parser_flow.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses the `copy(expr)` and `drop(expr)` intrinsic forms.

copy and drop are intrinsic call forms that share one shape and differ only in node kind.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_flow.cpp`. On failure it does the following,
without any silent fallback: a missing paren or operand emits parse_expected_token.

**Preconditions.** the operand binds at the lowest precedence inside the parens.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(operand).

**Failure paths.** a missing paren or operand emits parse_expected_token.

**Evidence.** drop-expression case in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing paren or operand emits parse_expected_token. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing paren or operand emits parse_expected_token.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the operand binds at the lowest precedence inside the parens.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the operand binds at the lowest precedence inside the parens.

