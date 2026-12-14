# PARSER-304

One-token lookahead, including the second half of a split '>>'.

Source: `hot/parser/parser.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

One-token lookahead, including the second half of a split '>>'.

Struct-literal and path decisions need one token of lookahead without consuming.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser.cpp`. On failure it does the following,
without any silent fallback: none.

**Preconditions.** at most one token of lookahead is required anywhere in the grammar.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1); at most one lexer call per distinct peek.

**Failure paths.** none.

**Evidence.** struct literal and path continuation cases in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** none. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   none.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: at most one token of lookahead is required anywhere in the grammar.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: at most one token of lookahead is required anywhere in the grammar.

