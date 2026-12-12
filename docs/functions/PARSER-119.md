# PARSER-119

Parses enum declarations with payload-bearing variants and optional explicit discriminants.

Source: `hot/parser/parser_decls_types.cpp`.

## Tier 1: Beginner

Parses enum declarations with payload-bearing variants and optional explicit discriminants.

Variant tables drive match exhaustiveness (TTH-016), so payloads and discriminants must survive parsing intact.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_types.cpp`. On failure it does the following,
without any silent fallback: a malformed variant emits parse_expected_token and keeps the partially filled variant; a missing brace emits parse_missing_block_brace.

**Preconditions.** discriminants are non-negative integer literals in 0.1.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(variants + payload types).

**Failure paths.** a malformed variant emits parse_expected_token and keeps the partially filled variant; a missing brace emits parse_missing_block_brace.

**Evidence.** enum-decl case in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a malformed variant emits parse_expected_token and keeps the partially filled variant; a missing brace emits parse_missing_block_brace. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   discriminants are non-negative integer literals in 0.1.

