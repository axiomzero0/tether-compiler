# PARSER-114

Parses trailing contract clauses: requires/ensures/decreases expressions and reads/modifies footprint lists.

Source: `hot/parser/parser_decls_fns.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses trailing contract clauses: requires/ensures/decreases expressions and reads/modifies footprint lists.

TTH-002 section 13.4 and TTH-010 fix the clause forms; clause payload text is preserved as interned slices for proof tooling.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_fns.cpp`. On failure it does the following,
without any silent fallback: a missing expression or semicolon emits parse_expected_token or parse_missing_semicolon; unrecognized identifiers end the clause list without consuming.

**Preconditions.** clauses follow the effects clause; kind ids 1 and 2 come from names.hpp and 3..5 are parser-local encodings.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(clauses + payload expressions).

**Failure paths.** a missing expression or semicolon emits parse_expected_token or parse_missing_semicolon; unrecognized identifiers end the clause list without consuming.

**Evidence.** full-contract fn case in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing expression or semicolon emits parse_expected_token or parse_missing_semicolon; unrecognized identifiers end the clause list without consuming. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing expression or semicolon emits parse_expected_token or parse_missing_semicolon; unrecognized identifiers end the clause list without consuming.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: clauses follow the effects clause; kind ids 1 and 2 come from names.hpp and 3..5 are parser-local encodings.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: clauses follow the effects clause; kind ids 1 and 2 come from names.hpp and 3..5 are parser-local encodings.

