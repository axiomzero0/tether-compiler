# LEXER-106

scans a double-quoted string literal, decoding the supported escapes and copying UTF-8 bytes verbatim, then interns the decoded value bytes in two bounded passes.

Source: `hot/lexer/lexer_literal.cpp`. Domain: `LEXER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

scans a double-quoted string literal, decoding the supported escapes and copying UTF-8 bytes verbatim, then interns the decoded value bytes in two bounded passes.

string values must reach the parser as interned decoded bytes with exact ranges, and capacity breaches must be reported rather than truncated silently (TTH-002 sections 5.5 and 5.6).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/lexer/lexer_literal.cpp`. On failure it does the following,
without any silent fallback: an unterminated string at end of input, carriage return, or line feed emits lex_unterminated_string; unsupported escapes emit lex_bad_escape; decoded content beyond k_max_string_bytes, arena exhaustion, or interner exhaustion emits driver_capacity_exceeded.

**Preconditions.** the current byte is an opening double quote; string content contains no raw line breaks so cursor columns stay exact.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(literal bytes) across two passes; the decode buffer is arena-reserved once per string.

**Failure paths.** an unterminated string at end of input, carriage return, or line feed emits lex_unterminated_string; unsupported escapes emit lex_bad_escape; decoded content beyond k_max_string_bytes, arena exhaustion, or interner exhaustion emits driver_capacity_exceeded.

**Evidence.** string escape, UTF-8, unterminated, and capacity cases of tests/unit/lexer/lexer_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** an unterminated string at end of input, carriage return, or line feed emits lex_unterminated_string; unsupported escapes emit lex_bad_escape; decoded content beyond k_max_string_bytes, arena exhaustion, or interner exhaustion emits driver_capacity_exceeded. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   an unterminated string at end of input, carriage return, or line feed emits lex_unterminated_string; unsupported escapes emit lex_bad_escape; decoded content beyond k_max_string_bytes, arena exhaustion, or interner exhaustion emits driver_capacity_exceeded.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the current byte is an opening double quote; string content contains no raw line breaks so cursor columns stay exact.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the current byte is an opening double quote; string content contains no raw line breaks so cursor columns stay exact.

