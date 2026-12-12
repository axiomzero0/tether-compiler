# PARSER-110

Parses the fn member list shared by traits and impls, tolerating prototype methods.

Source: `hot/parser/parser_decls_fns.cpp`.

## Tier 1: Beginner

Parses the fn member list shared by traits and impls, tolerating prototype methods.

Trait and impl bodies contain only functions in 0.1, so one loop serves both.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_fns.cpp`. On failure it does the following,
without any silent fallback: a non-fn token emits parse_expected_token and recovery skips to the closing brace.

**Preconditions.** the caller consumed the opening brace.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(methods).

**Failure paths.** a non-fn token emits parse_expected_token and recovery skips to the closing brace.

**Evidence.** trait-decl and impl-decl cases.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a non-fn token emits parse_expected_token and recovery skips to the closing brace. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the caller consumed the opening brace.

