# PARSER-230

Precedence-climbing expression core (TTH-002 section 12): right-associative assignment and unary chains, left-associative lattice, `as` casts, ranges, non-associative equality/relational/range with chaining rejection, and reserved compound assignments and `??`.

Source: `hot/parser/parser_expr.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Precedence-climbing expression core (TTH-002 section 12): right-associative assignment and unary chains, left-associative lattice, `as` casts, ranges, non-associative equality/relational/range with chaining rejection, and reserved compound assignments and `??`.

Deterministic associativity is a conformance obligation; chained comparisons and compound assignment are parse_invalid_operator_grouping and parse_reserved_construct.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_expr.cpp`. On failure it does the following,
without any silent fallback: chained non-associative operators and reserved operators emit their diagnostic and return an expr_error spanning the rejected chain; the recursion is depth-bounded.

**Preconditions.** allow_struct_literal flows to the primary parser; ranges bind at assignment level with a tightly bound right side.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(expression tokens); one node per operator.

**Failure paths.** chained non-associative operators and reserved operators emit their diagnostic and return an expr_error spanning the rejected chain; the recursion is depth-bounded.

**Evidence.** precedence, associativity, chained-comparison, and compound-assignment cases in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** chained non-associative operators and reserved operators emit their diagnostic and return an expr_error spanning the rejected chain; the recursion is depth-bounded. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   chained non-associative operators and reserved operators emit their diagnostic and return an expr_error spanning the rejected chain; the recursion is depth-bounded.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: allow_struct_literal flows to the primary parser; ranges bind at assignment level with a tightly bound right side.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: allow_struct_literal flows to the primary parser; ranges bind at assignment level with a tightly bound right side.

