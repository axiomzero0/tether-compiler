# PARSER-116

Parses the `#[name]` / `#[name(args)]` attribute list, maps names to canonical ids, lowers #[derive(Copy)] to the bare kAttrCopy form, and rejects the `@` dialect and unknown names.

Source: `hot/parser/parser_decls_items.cpp`.

## Tier 1: Beginner

Parses the `#[name]` / `#[name(args)]` attribute list, maps names to canonical ids, lowers #[derive(Copy)] to the bare kAttrCopy form, and rejects the `@` dialect and unknown names.

Dialect canonicalization C-01 and TTH-002-OQ-007 make the hash form the only attribute syntax and the registry closed at parse time.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_items.cpp`. On failure it does the following,
without any silent fallback: an `@` form, unknown name, or malformed bracket emits parse_invalid_attribute and the offending attribute is skipped; well-formed attributes are still collected.

**Preconditions.** attribute arguments are skipped by bracket/brace/paren depth and preserved as interned raw source slices.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(attribute tokens) with one interner insertion per argument slice.

**Failure paths.** an `@` form, unknown name, or malformed bracket emits parse_invalid_attribute and the offending attribute is skipped; well-formed attributes are still collected.

**Evidence.** PAR-008, @-rejection, repr/derive/non_exhaustive/effects/contract-attribute cases in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** an `@` form, unknown name, or malformed bracket emits parse_invalid_attribute and the offending attribute is skipped; well-formed attributes are still collected. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   attribute arguments are skipped by bracket/brace/paren depth and preserved as interned raw source slices.

