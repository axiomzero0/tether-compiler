# LEXER-105

scans an ASCII identifier, maps it to a keyword, a reserved keyword, the underscore, or an interned identifier, and stops with lex_unicode_identifier at the first non-ASCII byte (LEX-001, LEX-002).

Source: `hot/lexer/lexer.cpp`.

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

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** identifiers beyond k_max_ident_bytes emit driver_capacity_exceeded and the interned text is capped at the limit; interner exhaustion emits driver_capacity_exceeded with a zero text id; reserved keywords emit lex_reserved_construct. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the current byte starts an identifier; the interner was reserved.

