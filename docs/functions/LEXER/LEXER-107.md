# LEXER-107

scans every token introduced by a single quote: char literals with escapes or one UTF-8 scalar, and lifetime quotes whose interned name follows the quote.

Source: `hot/lexer/lexer_literal.cpp`. Domain: `LEXER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

scans every token introduced by a single quote: char literals with escapes or one UTF-8 scalar, and lifetime quotes whose interned name follows the quote.

the quote character is ambiguous between char literals and lifetimes, so the scanner decides by content shape: one content character followed by a closing quote is a char, any other identifier-shaped content is a lifetime (TTH-002 sections 5.4 and 13.15).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/lexer/lexer_literal.cpp`. On failure it does the following,
without any silent fallback: an empty or multi-character char body emits lex_bad_escape; a char or escape missing its closing quote before a line break or end of input emits lex_unterminated_string; unsupported escapes emit lex_bad_escape; lifetime names beyond k_max_ident_bytes or interner exhaustion emit driver_capacity_exceeded.

**Preconditions.** the current byte is a single quote; char content contains no raw line breaks.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(content bytes) with one bounded interner walk for lifetimes.

**Failure paths.** an empty or multi-character char body emits lex_bad_escape; a char or escape missing its closing quote before a line break or end of input emits lex_unterminated_string; unsupported escapes emit lex_bad_escape; lifetime names beyond k_max_ident_bytes or interner exhaustion emit driver_capacity_exceeded.

**Evidence.** char literal, lifetime, and quote-ambiguity cases of tests/unit/lexer/lexer_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** an empty or multi-character char body emits lex_bad_escape; a char or escape missing its closing quote before a line break or end of input emits lex_unterminated_string; unsupported escapes emit lex_bad_escape; lifetime names beyond k_max_ident_bytes or interner exhaustion emit driver_capacity_exceeded. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   an empty or multi-character char body emits lex_bad_escape; a char or escape missing its closing quote before a line break or end of input emits lex_unterminated_string; unsupported escapes emit lex_bad_escape; lifetime names beyond k_max_ident_bytes or interner exhaustion emit driver_capacity_exceeded.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the current byte is a single quote; char content contains no raw line breaks.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the current byte is a single quote; char content contains no raw line breaks.

