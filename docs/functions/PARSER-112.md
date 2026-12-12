# PARSER-112

Parses let, stack let, const, and static declarations with pattern or plain bindings, mandatory type annotations, and initializers.

Source: `hot/parser/parser_decls_fns.cpp`.

## Tier 1: Beginner

Parses let, stack let, const, and static declarations with pattern or plain bindings, mandatory type annotations, and initializers.

Tether has no inference (TTH-003), so a missing `: Type` is the PAR-001 conformance case; `stack let` records stack storage through the static flag.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_fns.cpp`. On failure it does the following,
without any silent fallback: a missing annotation emits parse_missing_type_annotation and a type_error slot; a missing semicolon emits parse_missing_semicolon; const/static without an initializer emit parse_expected_token.

**Preconditions.** the let/const/static keyword is current and consumed here; statement attributes arrive from the caller.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(declaration tokens) plus the initializer expression.

**Failure paths.** a missing annotation emits parse_missing_type_annotation and a type_error slot; a missing semicolon emits parse_missing_semicolon; const/static without an initializer emit parse_expected_token.

**Evidence.** PAR-001, stack-let, const, static, and pattern-binding cases in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing annotation emits parse_missing_type_annotation and a type_error slot; a missing semicolon emits parse_missing_semicolon; const/static without an initializer emit parse_expected_token. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the let/const/static keyword is current and consumed here; statement attributes arrive from the caller.

