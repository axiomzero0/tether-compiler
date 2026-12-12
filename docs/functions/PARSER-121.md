# PARSER-121

Parses trait declarations with optional supertraits and method members.

Source: `hot/parser/parser_decls_types.cpp`.

## Tier 1: Beginner

Parses trait declarations with optional supertraits and method members.

Trait methods share the function grammar and may omit bodies (prototypes).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_types.cpp`. On failure it does the following,
without any silent fallback: a missing brace emits parse_missing_block_brace; malformed methods recover at the next fn keyword.

**Preconditions.** attributes and visibility were consumed by the caller; is_unsafe came from the unsafe prefix.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(methods).

**Failure paths.** a missing brace emits parse_missing_block_brace; malformed methods recover at the next fn keyword.

**Evidence.** trait-decl case in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing brace emits parse_missing_block_brace; malformed methods recover at the next fn keyword. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   attributes and visibility were consumed by the caller; is_unsafe came from the unsafe prefix.

