# LEXER-104

scans an ASCII identifier, maps it to a keyword, a reserved keyword, the underscore, or an interned identifier, and stops with lex_unicode_identifier at the first non-ASCII byte (LEX-001, LEX-002).

Source: `hot/lexer/lexer.cpp`. Domain: `LEXER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

scans an ASCII identifier, maps it to a keyword, a reserved keyword, the underscore, or an interned identifier, and stops with lex_unicode_identifier at the first non-ASCII byte (LEX-001, LEX-002).

identifiers are ASCII-only by specification and reserved-but-rejected words are tokens with diagnostics, never identifiers (TTH-002 section 2.2, TTH-017 section 16).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/lexer/lexer.cpp`. On failure it does the following,
without any silent fallback: identifiers beyond k_max_ident_bytes emit driver_capacity_exceeded and the interned text is capped at the limit; interner exhaustion emits driver_capacity_exceeded with a zero text id; reserved keywords emit lex_reserved_construct.

**Preconditions.** the current byte starts an identifier; the interner was reserved.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(identifier bytes) plus one bounded interner walk.

**Failure paths.** identifiers beyond k_max_ident_bytes emit driver_capacity_exceeded and the interned text is capped at the limit; interner exhaustion emits driver_capacity_exceeded with a zero text id; reserved keywords emit lex_reserved_construct.

**Evidence.** LEX-001, LEX-002, keyword coverage, and the identifier-limit case of tests/unit/lexer/lexer_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** identifiers beyond k_max_ident_bytes emit driver_capacity_exceeded and the interned text is capped at the limit; interner exhaustion emits driver_capacity_exceeded with a zero text id; reserved keywords emit lex_reserved_construct. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   identifiers beyond k_max_ident_bytes emit driver_capacity_exceeded and the interned text is capped at the limit; interner exhaustion emits driver_capacity_exceeded with a zero text id; reserved keywords emit lex_reserved_construct.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the current byte starts an identifier; the interner was reserved.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the current byte starts an identifier; the interner was reserved.

