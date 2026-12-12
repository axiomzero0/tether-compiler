# PARSER-235

Builds a literal expression from one token and enforces the mandatory string/char suffix forms (`_str`, `_bytes`, `_cstr`, `_char); numeric suffixes arrive from the lexer's closed set.

Source: `hot/parser/parser_primary.cpp`.

## Tier 1: Beginner

Builds a literal expression from one token and enforces the mandatory string/char suffix forms (`_str`, `_bytes`, `_cstr`, `_char); numeric suffixes arrive from the lexer's closed set.

TTH-003 forbids untyped literals; the literal_kind encoding is base | suffix << 8 per names.hpp.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_primary.cpp`. On failure it does the following,
without any silent fallback: a missing or unknown string/char suffix emits parse_invalid_literal_suffix and the literal keeps suffix zero.

**Preconditions.** the caller passes the current token and this function advances past it.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) plus suffix text compare.

**Failure paths.** a missing or unknown string/char suffix emits parse_invalid_literal_suffix and the literal keeps suffix zero.

**Evidence.** literal-suffix cases in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing or unknown string/char suffix emits parse_invalid_literal_suffix and the literal keeps suffix zero. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the caller passes the current token and this function advances past it.

