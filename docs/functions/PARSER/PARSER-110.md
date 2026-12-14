# PARSER-110

Parses let, stack let, const, and static declarations with pattern or plain bindings, mandatory type annotations, and initializers.

Source: `hot/parser/parser_decls_fns.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses let, stack let, const, and static declarations with pattern or plain bindings, mandatory type annotations, and initializers.

Tether has no inference (TTH-003), so a missing `: Type` is the PAR-001 conformance case; `stack let` records stack storage through the static flag.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_fns.cpp`. On failure it does the following,
without any silent fallback: a missing annotation emits parse_missing_type_annotation and a type_error slot; a missing semicolon emits parse_missing_semicolon; const/static without an initializer emit parse_expected_token.

**Preconditions.** the let/const/static keyword is current and consumed here; statement attributes arrive from the caller.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(declaration tokens) plus the initializer expression.

**Failure paths.** a missing annotation emits parse_missing_type_annotation and a type_error slot; a missing semicolon emits parse_missing_semicolon; const/static without an initializer emit parse_expected_token.

**Evidence.** PAR-001, stack-let, const, static, and pattern-binding cases in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing annotation emits parse_missing_type_annotation and a type_error slot; a missing semicolon emits parse_missing_semicolon; const/static without an initializer emit parse_expected_token. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing annotation emits parse_missing_type_annotation and a type_error slot; a missing semicolon emits parse_missing_semicolon; const/static without an initializer emit parse_expected_token.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the let/const/static keyword is current and consumed here; statement attributes arrive from the caller.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the let/const/static keyword is current and consumed here; statement attributes arrive from the caller.

