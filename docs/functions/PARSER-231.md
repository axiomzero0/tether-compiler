# PARSER-231

Precedence-climbing expression core (TTH-002 section 12): right-associative assignment and unary chains, left-associative lattice, `as` casts, ranges, non-associative equality/relational/range with chaining rejection, and reserved compound assignments and `??`.

Source: `hot/parser/parser_expr.cpp`.

## Tier 1: Beginner

Precedence-climbing expression core (TTH-002 section 12): right-associative assignment and unary chains, left-associative lattice, `as` casts, ranges, non-associative equality/relational/range with chaining rejection, and reserved compound assignments and `??`.

Deterministic associativity is a conformance obligation; chained comparisons and compound assignment are parse_invalid_operator_grouping and parse_reserved_construct.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_expr.cpp`. On failure it does the following,
without any silent fallback: chained non-associative operators and reserved operators emit their diagnostic and return an expr_error spanning the rejected chain; the recursion is depth-bounded.

**Preconditions.** allow_struct_literal flows to the primary parser; ranges bind at assignment level with a tightly bound right side.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(expression tokens); one node per operator.

**Failure paths.** chained non-associative operators and reserved operators emit their diagnostic and return an expr_error spanning the rejected chain; the recursion is depth-bounded.

**Evidence.** precedence, associativity, chained-comparison, and compound-assignment cases in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** chained non-associative operators and reserved operators emit their diagnostic and return an expr_error spanning the rejected chain; the recursion is depth-bounded. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   allow_struct_literal flows to the primary parser; ranges bind at assignment level with a tightly bound right side.

