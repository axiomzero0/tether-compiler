# PARSER-248-parse-tuple-or-paren

Parses one statement: let/const/static declarations (with `stack let` via parse_var_decl), assignment and expression statements, return, defer, break/continue with optional labels and values, assert/assume (contextual keywords), scope<'a> blocks, unsafe blocks, and the control-flow expressions.

Source: `hot/parser/parser_stmt.cpp`.

## Tier 1: Beginner

Parses one statement: let/const/static declarations (with `stack let` via parse_var_decl), assignment and expression statements, return, defer, break/continue with optional labels and values, assert/assume (contextual keywords), scope<'a> blocks, unsafe blocks, and the control-flow expressions.

TTH-002 13.10/13.11 plus the TTH-017 binding decisions: `var` is reserved-rejected, compound assignments rejected, `assert`/`assume` are contextual statement heads, `scope<'a> { }` is a lifetime-scoped block.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_stmt.cpp`. On failure it does the following,
without any silent fallback: every malformed form emits its rule-specific parse_* diagnostic; reserved forms emit parse_reserved_construct and mark the statement expr_error.

**Preconditions.** struct literals are allowed in statement position (deterministic rule documented on parse_struct_literal); match scrutinees and for iterables disallow them so `{` starts the body.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(statement tokens).

**Failure paths.** every malformed form emits its rule-specific parse_* diagnostic; reserved forms emit parse_reserved_construct and mark the statement expr_error.

**Evidence.** statement, label, scope, assert, and reserved-rejection cases in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** every malformed form emits its rule-specific parse_* diagnostic; reserved forms emit parse_reserved_construct and mark the statement expr_error. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   struct literals are allowed in statement position (deterministic rule documented on parse_struct_literal); match scrutinees and for iterables disallow them so `{` starts the body.

