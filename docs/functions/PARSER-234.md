# PARSER-234

Parses primary expressions: literals with mandatory suffixes, self, copy/drop intrinsics, unsafe/const blocks, control flow, closures, tuples/parens, arrays, and identifier paths with struct literals.

Source: `hot/parser/parser_primary.cpp`.

## Tier 1: Beginner

Parses primary expressions: literals with mandatory suffixes, self, copy/drop intrinsics, unsafe/const blocks, control flow, closures, tuples/parens, arrays, and identifier paths with struct literals.

The primary layer decides the struct-literal ambiguity and anchors every postfix chain.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_primary.cpp`. On failure it does the following,
without any silent fallback: an unknown start emits parse_expected_token and returns expr_error without consuming structural delimiters (callers guarantee progress).

**Preconditions.** struct literals parse only when allow_struct_literal is set (see parse_struct_literal for the deterministic rule).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) dispatch plus the chosen form.

**Failure paths.** an unknown start emits parse_expected_token and returns expr_error without consuming structural delimiters (callers guarantee progress).

**Evidence.** literal, path, tuple, array, and control-flow cases in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** an unknown start emits parse_expected_token and returns expr_error without consuming structural delimiters (callers guarantee progress). There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   struct literals parse only when allow_struct_literal is set (see parse_struct_literal for the deterministic rule).

