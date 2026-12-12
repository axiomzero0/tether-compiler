# PARSER-102

Attribute grammar and container item forms of the parser: the #[...] attribute list with its id registry, argument skipping, mod declarations with nested items, use declarations, type aliases, extern blocks, and the shared struct and union field list.

Source: `hot/parser/parser_decls_items.cpp`.

## Tier 1: Beginner

Attribute grammar and container item forms of the parser: the #[...] attribute list with its id registry, argument skipping, mod declarations with nested items, use declarations, type aliases, extern blocks, and the shared struct and union field list.

TTH-002-OQ-007 and sections 8 through 13.8 fix the closed attribute registry and the container forms; isolating them beside the attribute tables keeps every parser declaration unit under the CEP-0 line bound.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_items.cpp`. On failure it does the following,
without any silent fallback: an invalid attribute emits parse_invalid_attribute and skips the offending entry; missing delimiters emit parse_missing_block_brace, parse_missing_semicolon, or parse_expected_token; recovery never fabricates valid semantics.

**Preconditions.** the item dispatch (parse_item in parser_decls.cpp) consumed nothing of these forms; the attribute-kind constants 1 and 2 come from names.hpp and the parser-local contract encodings 3..9 are defined below; the same contract spellings are re-encoded beside their consumer in parser_decls_fns.cpp because anonymous-namespace tables cannot cross translation units.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(tokens) per item; one arena bump per node and per list cell; no heap, no exceptions.

**Failure paths.** an invalid attribute emits parse_invalid_attribute and skips the offending entry; missing delimiters emit parse_missing_block_brace, parse_missing_semicolon, or parse_expected_token; recovery never fabricates valid semantics.

**Evidence.** PAR-008, PAR-010, mod, use, type-alias, extern-block, and field cases of tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** an invalid attribute emits parse_invalid_attribute and skips the offending entry; missing delimiters emit parse_missing_block_brace, parse_missing_semicolon, or parse_expected_token; recovery never fabricates valid semantics. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the item dispatch (parse_item in parser_decls.cpp) consumed nothing of these forms; the attribute-kind constants 1 and 2 come from names.hpp and the parser-local contract encodings 3..9 are defined below; the same contract spellings are re-encoded beside their consumer in parser_decls_fns.cpp because anonymous-namespace tables cannot cross translation units.

