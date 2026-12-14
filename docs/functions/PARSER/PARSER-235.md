# PARSER-235

Parses a struct literal `Path { field: expr, ... }` after its path was consumed, carrying the struct's name id on the literal node.

Source: `hot/parser/parser_primary.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses a struct literal `Path { field: expr, ... }` after its path was consumed, carrying the struct's name id on the literal node.

The deterministic statement-position rule: brace-literals attach to a preceding path in expression contexts (initializers, arguments, tails); match scrutinees and for iterables pass allow_struct_literal=false so `{` always starts the body — `if`/`while` conditions are parenthesized by the EBNF and therefore never ambiguous. The literal's name_id mirrors the consumed path's identifier so sema resolves the nominal without walking the callee node.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_primary.cpp`. On failure it does the following,
without any silent fallback: a missing field name or brace emits parse_expected_token or parse_missing_block_brace; shorthand fields become identifier expressions.

**Preconditions.** each initializer value carries its field name in Expr::name_id (parser-local encoding, documented gap).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(fields).

**Failure paths.** a missing field name or brace emits parse_expected_token or parse_missing_block_brace; shorthand fields become identifier expressions.

**Evidence.** struct-literal and disambiguation cases in tests/unit/parser/parser_test.cpp; the struct-literal construction conformance row.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing field name or brace emits parse_expected_token or parse_missing_block_brace; shorthand fields become identifier expressions. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing field name or brace emits parse_expected_token or parse_missing_block_brace; shorthand fields become identifier expressions.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: each initializer value carries its field name in Expr::name_id (parser-local encoding, documented gap).
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: each initializer value carries its field name in Expr::name_id (parser-local encoding, documented gap).

