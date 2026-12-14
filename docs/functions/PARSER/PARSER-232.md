# PARSER-232

Parses postfix chains: calls, index, field and method access, `::<T>` generic arguments (single colon pair), `?` propagation, and reserved `??`.

Source: `hot/parser/parser_expr.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses postfix chains: calls, index, field and method access, `::<T>` generic arguments (single colon pair), `?` propagation, and reserved `??`.

Postfix binds tighter than every prefix operator; `?` wraps its operand in expr_question.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_expr.cpp`. On failure it does the following,
without any silent fallback: `??` emits parse_reserved_construct and returns an expr_error; malformed delimiters emit parse_expected_token.

**Preconditions.** generic argument lists ride Expr::as_type for sema's check_generic_arguments.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(chain length).

**Failure paths.** `??` emits parse_reserved_construct and returns an expr_error; malformed delimiters emit parse_expected_token.

**Evidence.** generic-call and question-propagation cases in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** `??` emits parse_reserved_construct and returns an expr_error; malformed delimiters emit parse_expected_token. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   `??` emits parse_reserved_construct and returns an expr_error; malformed delimiters emit parse_expected_token.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: generic argument lists ride Expr::as_type for sema's check_generic_arguments.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: generic argument lists ride Expr::as_type for sema's check_generic_arguments.

