# PARSER-238-parse-generic-argument

Parses a type path with optional generic arguments in `<...>` or postfix `::<...>` form.

Source: `hot/parser/parser_types.cpp`.

## Tier 1: Beginner

Parses a type path with optional generic arguments in `<...>` or postfix `::<...>` form.

Nominal paths are stored as one joined interned id with the argument list in TypeExpr::args.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_types.cpp`. On failure it does the following,
without any silent fallback: a malformed argument list emits parse_invalid_generic_argument and yields the path without arguments.

**Preconditions.** parse_path_id stopped before the argument bracket.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(path segments + arguments).

**Failure paths.** a malformed argument list emits parse_invalid_generic_argument and yields the path without arguments.

**Evidence.** generic type cases in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a malformed argument list emits parse_invalid_generic_argument and yields the path without arguments. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   parse_path_id stopped before the argument bracket.

