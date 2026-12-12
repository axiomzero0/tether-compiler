# LEXER-107

scans a double-quoted string literal, decoding the supported escapes and copying UTF-8 bytes verbatim, then interns the decoded value bytes in two bounded passes.

Source: `hot/lexer/lexer_literal.cpp`.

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

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** an unterminated string at end of input, carriage return, or line feed emits lex_unterminated_string; unsupported escapes emit lex_bad_escape; decoded content beyond k_max_string_bytes, arena exhaustion, or interner exhaustion emits driver_capacity_exceeded. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the current byte is an opening double quote; string content contains no raw line breaks so cursor columns stay exact.

