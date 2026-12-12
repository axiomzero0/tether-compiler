# PARSER-230

Reports whether a token is a non-associative comparison or range operator (TTH-002 section 12).

Source: `hot/parser/parser_expr.cpp`.

## Tier 1: Beginner

Reports whether a token is a non-associative comparison or range operator (TTH-002 section 12).

The precedence ladder postfix > unary > as > mul > add > shift > relational > equality > & > ^ > | > && > || is data, not nested branches. The level values mirror the private Parser constants in parser.hpp (kept in sync by the precedence tests).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_expr.cpp`. On failure it does the following,
without any silent fallback: none; assignment (2) and range (2) are handled by the caller before the lattice climb.

**Preconditions.** levels are even so +2 yields the next level for left associativity.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) switch per operator token.

**Failure paths.** none; assignment (2) and range (2) are handled by the caller before the lattice climb.

**Evidence.** precedence and associativity cases in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; assignment (2) and range (2) are handled by the caller before the lattice climb. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   levels are even so +2 yields the next level for left associativity.

