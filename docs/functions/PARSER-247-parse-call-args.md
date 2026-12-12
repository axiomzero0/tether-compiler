# PARSER-247-parse-call-args

Parses postfix chains: calls, index, field and method access, `::<T>` generic arguments (single colon pair), `?` propagation, and reserved `??`.

Source: `hot/parser/parser_expr.cpp`.

## Tier 1: Beginner

Parses postfix chains: calls, index, field and method access, `::<T>` generic arguments (single colon pair), `?` propagation, and reserved `??`.

Postfix binds tighter than every prefix operator; `?` wraps its operand in expr_question.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_expr.cpp`. On failure it does the following,
without any silent fallback: `??` emits parse_reserved_construct and returns an expr_error; malformed delimiters emit parse_expected_token.

**Preconditions.** generic argument lists ride Expr::as_type for sema's check_generic_arguments.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(chain length).

**Failure paths.** `??` emits parse_reserved_construct and returns an expr_error; malformed delimiters emit parse_expected_token.

**Evidence.** generic-call and question-propagation cases in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** `??` emits parse_reserved_construct and returns an expr_error; malformed delimiters emit parse_expected_token. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   generic argument lists ride Expr::as_type for sema's check_generic_arguments.

