# PARSER-220

Statement layer of the parser: brace blocks with tail expressions and self-termination rules, the statement switch over declarations, control flow, assert/assume, scope blocks, and expression statements, plus the unit, tuple, and array aggregate expression forms.

Source: `hot/parser/parser_stmt.cpp`.

## Tier 1: Beginner

Statement layer of the parser: brace blocks with tail expressions and self-termination rules, the statement switch over declarations, control flow, assert/assume, scope blocks, and expression statements, plus the unit, tuple, and array aggregate expression forms.

TTH-002 section 13.10 fixes the statement grammar and its semicolon rules; isolating the statement layer from the former parser_expr.cpp unit keeps every hot translation unit under the CEP-0 line bound.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_stmt.cpp`. On failure it does the following,
without any silent fallback: a missing brace or semicolon emits parse_missing_block_brace or parse_missing_semicolon; a statement that makes no progress emits parse_expected_token and advances one token; malformed aggregates recover at their delimiters and never fabricate elements.

**Preconditions.** struct literals are allowed in statement position per the documented deterministic rule; the declaration and control-flow parsers are Parser members defined in sibling translation units.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(statements) with one arena node per statement and one cell per list member.

**Failure paths.** a missing brace or semicolon emits parse_missing_block_brace or parse_missing_semicolon; a statement that makes no progress emits parse_expected_token and advances one token; malformed aggregates recover at their delimiters and never fabricate elements.

**Evidence.** block, tail-expression, statement, tuple, unit, and array cases of tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing brace or semicolon emits parse_missing_block_brace or parse_missing_semicolon; a statement that makes no progress emits parse_expected_token and advances one token; malformed aggregates recover at their delimiters and never fabricate elements. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   struct literals are allowed in statement position per the documented deterministic rule; the declaration and control-flow parsers are Parser members defined in sibling translation units.

