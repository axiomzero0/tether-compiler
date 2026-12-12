# PARSER-108

Parses a type alias declaration with optional generic parameters.

Source: `hot/parser/parser_decls_items.cpp`.

## Tier 1: Beginner

Parses a type alias declaration with optional generic parameters.

Aliases are nominal-transparent declarations consumed by sema (TTH-003).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_items.cpp`. On failure it does the following,
without any silent fallback: a missing `=` emits parse_expected_token and the alias target stays null; a missing semicolon emits parse_missing_semicolon.

**Preconditions.** attributes and visibility were consumed by the caller.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(alias tokens).

**Failure paths.** a missing `=` emits parse_expected_token and the alias target stays null; a missing semicolon emits parse_missing_semicolon.

**Evidence.** type-alias case in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing `=` emits parse_expected_token and the alias target stays null; a missing semicolon emits parse_missing_semicolon. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   attributes and visibility were consumed by the caller.

