# PARSER-223

Parses `if (condition) block [else block | else if ...]` with parenthesized conditions per the EBNF.

Source: `hot/parser/parser_control.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses `if (condition) block [else block | else if ...]` with parenthesized conditions per the EBNF.

parenthesized conditions remove the struct-literal ambiguity by construction and the else-if chain is one recursive form.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_control.cpp`. On failure it does the following,
without any silent fallback: a missing paren or brace emits parse_expected_token or parse_missing_block_brace; the else-if chain is depth-bounded.

**Preconditions.** parenthesized conditions remove the struct-literal ambiguity by construction.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(condition + blocks).

**Failure paths.** a missing paren or brace emits parse_expected_token or parse_missing_block_brace; the else-if chain is depth-bounded.

**Evidence.** if/else cases in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing paren or brace emits parse_expected_token or parse_missing_block_brace; the else-if chain is depth-bounded. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing paren or brace emits parse_expected_token or parse_missing_block_brace; the else-if chain is depth-bounded.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: parenthesized conditions remove the struct-literal ambiguity by construction.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: parenthesized conditions remove the struct-literal ambiguity by construction.

