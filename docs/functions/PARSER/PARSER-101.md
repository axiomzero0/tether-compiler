# PARSER-101

Parses one import declaration of the compilation-unit header (TTH-002 section 13.2).

Source: `hot/parser/parser.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses one import declaration of the compilation-unit header (TTH-002 section 13.2).

imports share the use-decl grammar (one joined module path, wildcard rejected); routing through parse_use_decl keeps one byte-exact definition of that grammar.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser.cpp`. On failure it does the following,
without any silent fallback: a malformed path emits parse_expected_token, a wildcard emits parse_reserved_construct, a missing semicolon emits parse_missing_semicolon.

**Preconditions.** current_ is the import keyword; attributes and visibility do not apply to the unit header.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one interner insertion per path join.

**Failure paths.** a malformed path emits parse_expected_token, a wildcard emits parse_reserved_construct, a missing semicolon emits parse_missing_semicolon.

**Evidence.** module and import cases of tests/unit/parser/parser_cases.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a malformed path emits parse_expected_token, a wildcard emits parse_reserved_construct, a missing semicolon emits parse_missing_semicolon. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a malformed path emits parse_expected_token, a wildcard emits parse_reserved_construct, a missing semicolon emits parse_missing_semicolon.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: current_ is the import keyword; attributes and visibility do not apply to the unit header.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: current_ is the import keyword; attributes and visibility do not apply to the unit header.

