# LEXER-108

produces the next token: skips trivia, dispatches on the leading byte to identifiers, numbers, strings, quotes, or operators, and converts every unrecognized byte sequence into one diagnostic.

Source: `hot/lexer/lexer.cpp`. Domain: `LEXER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

produces the next token: skips trivia, dispatches on the leading byte to identifiers, numbers, strings, quotes, or operators, and converts every unrecognized byte sequence into one diagnostic.

the parser consumes a linear token stream that must terminate at end_of_file while recovering from arbitrary malformed bytes without silent truncation (TTH-002 section 3); at token-start position a valid non-ASCII sequence can only be identifier content, so it reports lex_unicode_identifier (LEX-002) and only malformed bytes report lex_unknown_character.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/lexer/lexer.cpp`. On failure it does the following,
without any silent fallback: malformed bytes emit lex_unknown_character and valid non-ASCII sequences in token-start position emit lex_unicode_identifier, one per sequence or single byte, and scanning continues; end of input yields a zero-width end_of_file token.

**Preconditions.** source data lives as long as the lexer; the interner was reserved.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(source bytes) overall; O(1) per token.

**Failure paths.** malformed bytes emit lex_unknown_character and valid non-ASCII sequences in token-start position emit lex_unicode_identifier, one per sequence or single byte, and scanning continues; end of input yields a zero-width end_of_file token.

**Evidence.** LEX-001 through LEX-006 end to end plus the unknown-character cases of tests/unit/lexer/lexer_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** malformed bytes emit lex_unknown_character and valid non-ASCII sequences in token-start position emit lex_unicode_identifier, one per sequence or single byte, and scanning continues; end of input yields a zero-width end_of_file token. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   malformed bytes emit lex_unknown_character and valid non-ASCII sequences in token-start position emit lex_unicode_identifier, one per sequence or single byte, and scanning continues; end of input yields a zero-width end_of_file token.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: source data lives as long as the lexer; the interner was reserved.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: source data lives as long as the lexer; the interner was reserved.

