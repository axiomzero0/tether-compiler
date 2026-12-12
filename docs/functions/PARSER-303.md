# PARSER-303

Parses one import declaration of the compilation-unit header (TTH-002 section 13.2).

Source: `hot/parser/parser.cpp`.

## Tier 1: Beginner

Parses one import declaration of the compilation-unit header (TTH-002 section 13.2).

imports share the use-decl grammar (one joined module path, wildcard rejected); routing through parse_use_decl keeps one byte-exact definition of that grammar.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser.cpp`. On failure it does the following,
without any silent fallback: a malformed path emits parse_expected_token, a wildcard emits parse_reserved_construct, a missing semicolon emits parse_missing_semicolon.

**Preconditions.** current_ is the import keyword; attributes and visibility do not apply to the unit header.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one interner insertion per path join.

**Failure paths.** a malformed path emits parse_expected_token, a wildcard emits parse_reserved_construct, a missing semicolon emits parse_missing_semicolon.

**Evidence.** module and import cases of tests/unit/parser/parser_cases.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a malformed path emits parse_expected_token, a wildcard emits parse_reserved_construct, a missing semicolon emits parse_missing_semicolon. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   current_ is the import keyword; attributes and visibility do not apply to the unit header.

