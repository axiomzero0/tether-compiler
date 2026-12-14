# LEXER-103

skips whitespace and line comments and consumes possibly nested block comments until the next token start or end of input.

Source: `hot/lexer/lexer.cpp`. Domain: `LEXER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

skips whitespace and line comments and consumes possibly nested block comments until the next token start or end of input.

comments are discarded after lexical analysis while nested block comments must balance before the token stream resumes (TTH-002 section 3.2, LEX-003).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/lexer/lexer.cpp`. On failure it does the following,
without any silent fallback: an unterminated block comment emits lex_unterminated_block_comment at the comment start and scanning resumes at end of input.

**Preconditions.** whitespace is space, tab, line feed, and carriage return; a lone carriage return counts as a line break.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(consumed bytes); comment nesting depth is bounded by source size.

**Failure paths.** an unterminated block comment emits lex_unterminated_block_comment at the comment start and scanning resumes at end of input.

**Evidence.** LEX-003 plus the comment cases of tests/unit/lexer/lexer_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** an unterminated block comment emits lex_unterminated_block_comment at the comment start and scanning resumes at end of input. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   an unterminated block comment emits lex_unterminated_block_comment at the comment start and scanning resumes at end of input.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: whitespace is space, tab, line feed, and carriage return; a lone carriage return counts as a line break.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: whitespace is space, tab, line feed, and carriage return; a lone carriage return counts as a line break.

