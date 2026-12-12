# PARSER-224

Parses `if (condition) block [else block | else if ...]` with parenthesized conditions per the EBNF.

Source: `hot/parser/parser_control.cpp`.

## Tier 1: Beginner

Parses `if (condition) block [else block | else if ...]` with parenthesized conditions per the EBNF.

parenthesized conditions remove the struct-literal ambiguity by construction and the else-if chain is one recursive form.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_control.cpp`. On failure it does the following,
without any silent fallback: a missing paren or brace emits parse_expected_token or parse_missing_block_brace; the else-if chain is depth-bounded.

**Preconditions.** parenthesized conditions remove the struct-literal ambiguity by construction.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(condition + blocks).

**Failure paths.** a missing paren or brace emits parse_expected_token or parse_missing_block_brace; the else-if chain is depth-bounded.

**Evidence.** if/else cases in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing paren or brace emits parse_expected_token or parse_missing_block_brace; the else-if chain is depth-bounded. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   parenthesized conditions remove the struct-literal ambiguity by construction.

