# PARSER-251-parse-copy-drop-expr

Parses the `self` value expression with its canonical names.hpp id.

Source: `hot/parser/parser_flow.cpp`.

## Tier 1: Beginner

Parses the `self` value expression with its canonical names.hpp id.

the self value is one canonical names.hpp id, so the form is a single interned lookup.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_flow.cpp`. On failure it does the following,
without any silent fallback: none; the token is guaranteed by the caller.

**Preconditions.** the current token is the self keyword, guaranteed by the caller's dispatch.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1).

**Failure paths.** none; the token is guaranteed by the caller.

**Evidence.** self-expression case in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; the token is guaranteed by the caller. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the current token is the self keyword, guaranteed by the caller's dispatch.

