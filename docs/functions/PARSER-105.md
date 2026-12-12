# PARSER-105

Parses a `a::b::c` path into one joined interned id, with an optional leading `::`.

Source: `hot/parser/parser_decls.cpp`.

## Tier 1: Beginner

Parses a `a::b::c` path into one joined interned id, with an optional leading `::`.

Use declarations, pub(in path), and reads/modifies footprints share one path form.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls.cpp`. On failure it does the following,
without any silent fallback: a missing identifier emits parse_expected_token and returns zero or the partial path id.

**Preconditions.** the caller handles path-adjacent constructs such as wildcard imports.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one interner insertion per join.

**Failure paths.** a missing identifier emits parse_expected_token and returns zero or the partial path id.

**Evidence.** use-decl and visibility tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing identifier emits parse_expected_token and returns zero or the partial path id. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the caller handles path-adjacent constructs such as wildcard imports.

