# PARSER-220

Parses a `{ ... }` block: statements plus an optional tail expression; self-terminating control-flow expressions need no semicolon.

Source: `hot/parser/parser_stmt.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses a `{ ... }` block: statements plus an optional tail expression; self-terminating control-flow expressions need no semicolon.

TTH-002 13.10 fixes the statement grammar; the tail expression is the block's value.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_stmt.cpp`. On failure it does the following,
without any silent fallback: a missing brace emits parse_missing_block_brace; a non-terminated non-control expression emits parse_missing_semicolon and is kept as an expr_stmt; a no-progress parse emits parse_expected_token and advances one token to guarantee termination.

**Preconditions.** the depth bound bounds block nesting; struct literals are allowed anywhere in blocks (Rust-style statement rule, see parse_statement).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(statements).

**Failure paths.** a missing brace emits parse_missing_block_brace; a non-terminated non-control expression emits parse_missing_semicolon and is kept as an expr_stmt; a no-progress parse emits parse_expected_token and advances one token to guarantee termination.

**Evidence.** block, PAR-005, and tail-expression cases in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing brace emits parse_missing_block_brace; a non-terminated non-control expression emits parse_missing_semicolon and is kept as an expr_stmt; a no-progress parse emits parse_expected_token and advances one token to guarantee termination. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing brace emits parse_missing_block_brace; a non-terminated non-control expression emits parse_missing_semicolon and is kept as an expr_stmt; a no-progress parse emits parse_expected_token and advances one token to guarantee termination.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the depth bound bounds block nesting; struct literals are allowed anywhere in blocks (Rust-style statement rule, see parse_statement).
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the depth bound bounds block nesting; struct literals are allowed anywhere in blocks (Rust-style statement rule, see parse_statement).

