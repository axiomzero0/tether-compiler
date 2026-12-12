# PARSER-240-parse-type-list

Parses an array size: a suffixed integer literal or a constant expression.

Source: `hot/parser/parser_types.cpp`.

## Tier 1: Beginner

Parses an array size: a suffixed integer literal or a constant expression.

array sizes carry either a constant value or an expression slot, and the distinction must survive into the type node for layout.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_types.cpp`. On failure it does the following,
without any silent fallback: a non-literal size yields an expression node without a constant value; an unknown start emits parse_expected_token.

**Preconditions.** the caller copies const_value / size_expr onto the array type node.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(size tokens).

**Failure paths.** a non-literal size yields an expression node without a constant value; an unknown start emits parse_expected_token.

**Evidence.** array-type case in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a non-literal size yields an expression node without a constant value; an unknown start emits parse_expected_token. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the caller copies const_value / size_expr onto the array type node.

