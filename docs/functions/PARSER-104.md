# PARSER-104

Skips one bracketed attribute argument group and reports the byte offset of its closing parenthesis.

Source: `hot/parser/parser_decls_items.cpp`.

## Tier 1: Beginner

Skips one bracketed attribute argument group and reports the byte offset of its closing parenthesis.

Argument payloads are preserved as raw source text, so scanning must balance nested delimiters without interpreting them.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_items.cpp`. On failure it does the following,
without any silent fallback: returns false at end of file with unbalanced delimiters; the caller emits parse_invalid_attribute.

**Preconditions.** the opening parenthesis was already consumed.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(argument tokens).

**Failure paths.** returns false at end of file with unbalanced delimiters; the caller emits parse_invalid_attribute.

**Evidence.** #[repr(packed(1))] and #[effects(io, alloc)] cases.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns false at end of file with unbalanced delimiters; the caller emits parse_invalid_attribute. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the opening parenthesis was already consumed.

