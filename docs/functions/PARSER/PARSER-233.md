# PARSER-233

Parses primary expressions: literals with mandatory suffixes, self, copy/drop intrinsics, unsafe/const blocks, control flow, closures, tuples/parens, arrays, and identifier paths with struct literals.

Source: `hot/parser/parser_primary.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses primary expressions: literals with mandatory suffixes, self, copy/drop intrinsics, unsafe/const blocks, control flow, closures, tuples/parens, arrays, and identifier paths with struct literals.

The primary layer decides the struct-literal ambiguity and anchors every postfix chain.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_primary.cpp`. On failure it does the following,
without any silent fallback: an unknown start emits parse_expected_token and returns expr_error without consuming structural delimiters (callers guarantee progress).

**Preconditions.** struct literals parse only when allow_struct_literal is set (see parse_struct_literal for the deterministic rule).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) dispatch plus the chosen form.

**Failure paths.** an unknown start emits parse_expected_token and returns expr_error without consuming structural delimiters (callers guarantee progress).

**Evidence.** literal, path, tuple, array, and control-flow cases in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** an unknown start emits parse_expected_token and returns expr_error without consuming structural delimiters (callers guarantee progress). The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   an unknown start emits parse_expected_token and returns expr_error without consuming structural delimiters (callers guarantee progress).
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: struct literals parse only when allow_struct_literal is set (see parse_struct_literal for the deterministic rule).
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: struct literals parse only when allow_struct_literal is set (see parse_struct_literal for the deterministic rule).

