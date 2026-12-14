# PARSER-231

Parses prefix operators: negation, logical not, bitwise-not (collapsed onto UnaryOp::not_, documented gap), dereference, shared and mutable address-of, and move.

Source: `hot/parser/parser_expr.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses prefix operators: negation, logical not, bitwise-not (collapsed onto UnaryOp::not_, documented gap), dereference, shared and mutable address-of, and move.

Unary operators are right-associative by recursion (TTH-002 section 12).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_expr.cpp`. On failure it does the following,
without any silent fallback: an operand error propagates as an expr_unary over an expr_error subtree; unknown starts fall through to postfix.

**Preconditions.** `& mut` maps onto Expr::is_mut; there is no distinct bitwise-not op in the AST.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) per prefix.

**Failure paths.** an operand error propagates as an expr_unary over an expr_error subtree; unknown starts fall through to postfix.

**Evidence.** right-associative unary and &mut cases in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** an operand error propagates as an expr_unary over an expr_error subtree; unknown starts fall through to postfix. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   an operand error propagates as an expr_unary over an expr_error subtree; unknown starts fall through to postfix.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: `& mut` maps onto Expr::is_mut; there is no distinct bitwise-not op in the AST.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: `& mut` maps onto Expr::is_mut; there is no distinct bitwise-not op in the AST.

