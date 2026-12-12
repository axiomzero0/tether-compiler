# PARSER-111

Interns a prefixed spelling such as the 'dyn Trait' form.

Source: `hot/parser/parser_decls_types.cpp`.

## Tier 1: Beginner

Interns a prefixed spelling such as the 'dyn Trait' form.

Constructs without a dedicated AST field keep their exact source text in one interned id; the dyn type form is built by parse_type_path (parser_types.cpp), so the helper lives with the type grammar.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_types.cpp`. On failure it does the following,
without any silent fallback: returns the input id when interning fails.

**Preconditions.** prefix plus identifier fits the 530-byte buffer.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one buffer copy plus one interner insertion.

**Failure paths.** returns the input id when interning fails.

**Evidence.** dyn type cases in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns the input id when interning fails. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   prefix plus identifier fits the 530-byte buffer.

