# PARSER-250-parse-capture-list

Parses closures with explicit captures: `[move]? `|`` capture-params ``|`` with copy/move/ref/ref-mut modes per item, optional `-> Type`, and a block or expression body.

Source: `hot/parser/parser_closure.cpp`.

## Tier 1: Beginner

Parses closures with explicit captures: `[move]? `|`` capture-params ``|`` with copy/move/ref/ref-mut modes per item, optional `-> Type`, and a block or expression body.

TTH-002 leaves the closure grammar open (13.12 amendment in TTH-017); 0.1 fixes the Rust-style pipes with mode-prefixed explicit captures, and `move ||` grants the move-all form.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_closure.cpp`. On failure it does the following,
without any silent fallback: a missing closing pipe emits parse_expected_token; capture-list failures surface through parse_capture_list.

**Preconditions.** param types after `:` are parsed and discarded (no AST slot, documented gap); the body block is stored void* in Expr::body.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(captures + body).

**Failure paths.** a missing closing pipe emits parse_expected_token; capture-list failures surface through parse_capture_list.

**Evidence.** closure-with-explicit-captures case in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing closing pipe emits parse_expected_token; capture-list failures surface through parse_capture_list. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   param types after `:` are parsed and discarded (no AST slot, documented gap); the body block is stored void* in Expr::body.

