# PARSER-107

Parses struct declarations in brace and tuple form, including fields with attributes, visibility, and mutability.

Source: `hot/parser/parser_decls_types.cpp`.

## Tier 1: Beginner

Parses struct declarations in brace and tuple form, including fields with attributes, visibility, and mutability.

TTH-002 section 9 fixes the two struct forms and the field grammar shared with unions.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_types.cpp`. On failure it does the following,
without any silent fallback: a missing name, colon, or type emits the corresponding parse_* diagnostic; a missing body brace emits parse_missing_block_brace.

**Preconditions.** attributes and visibility were consumed by the caller; field parsing stops at the closing brace.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(fields) with one node per field and one interner id per name.

**Failure paths.** a missing name, colon, or type emits the corresponding parse_* diagnostic; a missing body brace emits parse_missing_block_brace.

**Evidence.** struct-decl and tuple-struct cases in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing name, colon, or type emits the corresponding parse_* diagnostic; a missing body brace emits parse_missing_block_brace. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   attributes and visibility were consumed by the caller; field parsing stops at the closing brace.

