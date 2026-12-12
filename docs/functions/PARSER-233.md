# PARSER-233

Primary expression layer of the parser: the primary dispatch over every expression head, literals with mandatory suffixes, and struct literals over a consumed path. Closures, capture lists, and the parallel-array capture helpers live in parser_closure.cpp.

Source: `hot/parser/parser_primary.cpp`.

## Tier 1: Beginner

Primary expression layer of the parser: the primary dispatch over every expression head, literals with mandatory suffixes, and struct literals over a consumed path. Closures, capture lists, and the parallel-array capture helpers live in parser_closure.cpp.

TTH-002 sections 12 and 13.12 fix the primary forms; the primary layer decides the struct-literal ambiguity and anchors every postfix chain, and isolating the closure machinery keeps every hot unit under the CEP-0 line bound.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_primary.cpp`. On failure it does the following,
without any silent fallback: an unknown start emits parse_expected_token and returns expr_error without consuming structural delimiters; a missing or unknown string or char suffix emits parse_invalid_literal_suffix; missing delimiters emit parse_expected_token or parse_missing_block_brace.

**Preconditions.** struct literals parse only when allow_struct_literal is set, per the deterministic statement-position rule documented on parse_struct_literal; the control-flow, closure, tuple, and array parsers are Parser members in sibling units.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) dispatch plus the chosen form; one arena node per element.

**Failure paths.** an unknown start emits parse_expected_token and returns expr_error without consuming structural delimiters; a missing or unknown string or char suffix emits parse_invalid_literal_suffix; missing delimiters emit parse_expected_token or parse_missing_block_brace.

**Evidence.** literal-suffix, struct-literal disambiguation, and primary-dispatch cases of tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** an unknown start emits parse_expected_token and returns expr_error without consuming structural delimiters; a missing or unknown string or char suffix emits parse_invalid_literal_suffix; missing delimiters emit parse_expected_token or parse_missing_block_brace. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   struct literals parse only when allow_struct_literal is set, per the deterministic statement-position rule documented on parse_struct_literal; the control-flow, closure, tuple, and array parsers are Parser members in sibling units.

