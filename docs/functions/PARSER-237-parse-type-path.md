# PARSER-237-parse-type-path

Parses any type expression: reference, raw pointer, array, slice, tuple, unit, never, function type with effects, dyn trait, Self, and paths with generic arguments.

Source: `hot/parser/parser_types.cpp`.

## Tier 1: Beginner

Parses any type expression: reference, raw pointer, array, slice, tuple, unit, never, function type with effects, dyn trait, Self, and paths with generic arguments.

TTH-002 section 13.9 fixes the closed type grammar; missing components yield type_error slots, never silent defaults.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_types.cpp`. On failure it does the following,
without any silent fallback: an unknown type start emits parse_expected_token and returns type_error; a missing array bracket or fn-type effects emits the matching parse_* diagnostic.

**Preconditions.** generic arguments after a type path use `<...>` or the postfix `::<...>` form; both are accepted and documented.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(type tokens); recursion bounded by k_max_parse_depth.

**Failure paths.** an unknown type start emits parse_expected_token and returns type_error; a missing array bracket or fn-type effects emits the matching parse_* diagnostic.

**Evidence.** type-shape cases in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** an unknown type start emits parse_expected_token and returns type_error; a missing array bracket or fn-type effects emits the matching parse_* diagnostic. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   generic arguments after a type path use `<...>` or the postfix `::<...>` form; both are accepted and documented.

