# LEXER-108

matches the longest operator or punctuation form at the cursor using the ordered kOperators table.

Source: `hot/lexer/lexer.cpp`.

## Tier 1: Beginner

matches the longest operator or punctuation form at the cursor using the ordered kOperators table.

longest-match ordering (for example >>= before >> before >=) is mandated by TTH-002 section 6 and the table encodes it as data instead of nested branches.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/lexer/lexer.cpp`. On failure it does the following,
without any silent fallback: a character outside the operator set yields a zero-width end_of_file sentinel token; the driver loop converts that sentinel into a lex_unknown_character diagnostic and advances one UTF-8 sequence.

**Preconditions.** at least one byte remains; kOperators lists longer forms before their prefixes.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(table size) per token with O(1) view comparisons.

**Failure paths.** a character outside the operator set yields a zero-width end_of_file sentinel token; the driver loop converts that sentinel into a lex_unknown_character diagnostic and advances one UTF-8 sequence.

**Evidence.** operator longest-match and single-character cases of tests/unit/lexer/lexer_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a character outside the operator set yields a zero-width end_of_file sentinel token; the driver loop converts that sentinel into a lex_unknown_character diagnostic and advances one UTF-8 sequence. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   at least one byte remains; kOperators lists longer forms before their prefixes.

