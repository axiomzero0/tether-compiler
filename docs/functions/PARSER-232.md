# PARSER-232

Parses prefix operators: negation, logical not, bitwise-not (collapsed onto UnaryOp::not_, documented gap), dereference, shared and mutable address-of, and move.

Source: `hot/parser/parser_expr.cpp`.

## Tier 1: Beginner

Parses prefix operators: negation, logical not, bitwise-not (collapsed onto UnaryOp::not_, documented gap), dereference, shared and mutable address-of, and move.

Unary operators are right-associative by recursion (TTH-002 section 12).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_expr.cpp`. On failure it does the following,
without any silent fallback: an operand error propagates as an expr_unary over an expr_error subtree; unknown starts fall through to postfix.

**Preconditions.** `& mut` maps onto Expr::is_mut; there is no distinct bitwise-not op in the AST.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) per prefix.

**Failure paths.** an operand error propagates as an expr_unary over an expr_error subtree; unknown starts fall through to postfix.

**Evidence.** right-associative unary and &mut cases in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** an operand error propagates as an expr_unary over an expr_error subtree; unknown starts fall through to postfix. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   `& mut` maps onto Expr::is_mut; there is no distinct bitwise-not op in the AST.

