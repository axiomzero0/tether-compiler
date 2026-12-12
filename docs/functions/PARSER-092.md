# PARSER-092

Parses a call argument list with optional trailing commas.

Source: `hot/parser/parser_expr.cpp`.

## Tier 1: Beginner

Parses a call argument list with optional trailing commas.

calls and method calls share one argument list shape, so the delimiter handling and trailing-comma rule exist once.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_expr.cpp`. On failure it does the following,
without any silent fallback: a missing closing paren emits parse_expected_token; argument errors stop the list.

**Preconditions.** the caller saw the opening paren; this function consumes both delimiters.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(arguments).

**Failure paths.** a missing closing paren emits parse_expected_token; argument errors stop the list.

**Evidence.** call and generic-call cases.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing closing paren emits parse_expected_token; argument errors stop the list. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the caller saw the opening paren; this function consumes both delimiters.

