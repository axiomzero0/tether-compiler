# PARSER-246-parse-defer-stmt

Parses `return [expr]`; a bare return carries no operand and means unit.

Source: `hot/parser/parser_flow.cpp`.

## Tier 1: Beginner

Parses `return [expr]`; a bare return carries no operand and means unit.

a bare return means unit, so the operand is parsed only when the next token starts an expression.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_flow.cpp`. On failure it does the following,
without any silent fallback: the caller consumes the terminating semicolon.

**Preconditions.** an expression follows only when the next token starts one.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(returned expression).

**Failure paths.** the caller consumes the terminating semicolon.

**Evidence.** bare-return case in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** the caller consumes the terminating semicolon. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   an expression follows only when the next token starts one.

