# PARSER-225

Parses `defer [captures] expression ;` into a DeferStmt with its capture arrays.

Source: `hot/parser/parser_flow.cpp`.

## Tier 1: Beginner

Parses `defer [captures] expression ;` into a DeferStmt with its capture arrays.

defer is a statement with an optional bracketed capture list, so the capture arrays ride the dedicated DeferStmt node.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_flow.cpp`. On failure it does the following,
without any silent fallback: a missing semicolon emits parse_missing_semicolon; capture-list failures surface through the list parser.

**Preconditions.** the bracket capture form is unambiguous directly after the defer keyword.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(captures + action).

**Failure paths.** a missing semicolon emits parse_missing_semicolon; capture-list failures surface through the list parser.

**Evidence.** defer-capture case in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing semicolon emits parse_missing_semicolon; capture-list failures surface through the list parser. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the bracket capture form is unambiguous directly after the defer keyword.

