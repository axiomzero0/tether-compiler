# PARSER-221

Parses a `{ ... }` block: statements plus an optional tail expression; self-terminating control-flow expressions need no semicolon.

Source: `hot/parser/parser_stmt.cpp`.

## Tier 1: Beginner

Parses a `{ ... }` block: statements plus an optional tail expression; self-terminating control-flow expressions need no semicolon.

TTH-002 13.10 fixes the statement grammar; the tail expression is the block's value.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_stmt.cpp`. On failure it does the following,
without any silent fallback: a missing brace emits parse_missing_block_brace; a non-terminated non-control expression emits parse_missing_semicolon and is kept as an expr_stmt; a no-progress parse emits parse_expected_token and advances one token to guarantee termination.

**Preconditions.** the depth bound bounds block nesting; struct literals are allowed anywhere in blocks (Rust-style statement rule, see parse_statement).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(statements).

**Failure paths.** a missing brace emits parse_missing_block_brace; a non-terminated non-control expression emits parse_missing_semicolon and is kept as an expr_stmt; a no-progress parse emits parse_expected_token and advances one token to guarantee termination.

**Evidence.** block, PAR-005, and tail-expression cases in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing brace emits parse_missing_block_brace; a non-terminated non-control expression emits parse_missing_semicolon and is kept as an expr_stmt; a no-progress parse emits parse_expected_token and advances one token to guarantee termination. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the depth bound bounds block nesting; struct literals are allowed anywhere in blocks (Rust-style statement rule, see parse_statement).

