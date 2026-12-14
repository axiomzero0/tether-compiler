# PARSER-118

Parses a type alias declaration with optional generic parameters.

Source: `hot/parser/parser_decls_items.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses a type alias declaration with optional generic parameters.

Aliases are nominal-transparent declarations consumed by sema (TTH-003).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_items.cpp`. On failure it does the following,
without any silent fallback: a missing `=` emits parse_expected_token and the alias target stays null; a missing semicolon emits parse_missing_semicolon.

**Preconditions.** attributes and visibility were consumed by the caller.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(alias tokens).

**Failure paths.** a missing `=` emits parse_expected_token and the alias target stays null; a missing semicolon emits parse_missing_semicolon.

**Evidence.** type-alias case in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing `=` emits parse_expected_token and the alias target stays null; a missing semicolon emits parse_missing_semicolon. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing `=` emits parse_expected_token and the alias target stays null; a missing semicolon emits parse_missing_semicolon.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: attributes and visibility were consumed by the caller.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: attributes and visibility were consumed by the caller.

