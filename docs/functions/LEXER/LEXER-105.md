# LEXER-105

scans integer and floating literals with base prefixes 0b, 0o, 0x, digit separators, optional fraction and exponent, and a mandatory suffix from the closed suffix set (LEX-005, LEX-006).

Source: `hot/lexer/lexer.cpp`. Domain: `LEXER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

scans integer and floating literals with base prefixes 0b, 0o, 0x, digit separators, optional fraction and exponent, and a mandatory suffix from the closed suffix set (LEX-005, LEX-006).

Tether forbids untyped numeric literals, so every numeric token carries an explicit suffix, and out-of-range values are rejected against the suffix width (TTH-002 section 5).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/lexer/lexer.cpp`. On failure it does the following,
without any silent fallback: a missing suffix emits lex_unsuffixed_integer; a value beyond the suffix width or the 64-bit accumulator, a fraction above 19 digits, an exponent above 2 digits, or a decimal run above 20 digits emits lex_integer_overflow; a misplaced separator emits lex_digit_separator_misplaced; an unknown or mismatched suffix emits lex_invalid_suffix.

**Preconditions.** the current byte is a decimal digit; the token contains no newline so cursor columns stay exact.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(literal bytes) with O(1) accumulation per digit.

**Failure paths.** a missing suffix emits lex_unsuffixed_integer; a value beyond the suffix width or the 64-bit accumulator, a fraction above 19 digits, an exponent above 2 digits, or a decimal run above 20 digits emits lex_integer_overflow; a misplaced separator emits lex_digit_separator_misplaced; an unknown or mismatched suffix emits lex_invalid_suffix.

**Evidence.** LEX-005, LEX-006, separator, base, float, and digit-boundary cases of tests/unit/lexer/lexer_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing suffix emits lex_unsuffixed_integer; a value beyond the suffix width or the 64-bit accumulator, a fraction above 19 digits, an exponent above 2 digits, or a decimal run above 20 digits emits lex_integer_overflow; a misplaced separator emits lex_digit_separator_misplaced; an unknown or mismatched suffix emits lex_invalid_suffix. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing suffix emits lex_unsuffixed_integer; a value beyond the suffix width or the 64-bit accumulator, a fraction above 19 digits, an exponent above 2 digits, or a decimal run above 20 digits emits lex_integer_overflow; a misplaced separator emits lex_digit_separator_misplaced; an unknown or mismatched suffix emits lex_invalid_suffix.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the current byte is a decimal digit; the token contains no newline so cursor columns stay exact.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the current byte is a decimal digit; the token contains no newline so cursor columns stay exact.

