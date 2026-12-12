# PARSER-201

Type grammar of the parser: reference, raw pointer, array, slice, tuple, unit, never, function-pointer, dyn, and Self types, paths with generic argument lists in both `<...>` and `::<...>` form, lifetimes, array sizes, and the shared type lists.

Source: `hot/parser/parser_types.cpp`.

## Tier 1: Beginner

Type grammar of the parser: reference, raw pointer, array, slice, tuple, unit, never, function-pointer, dyn, and Self types, paths with generic argument lists in both `<...>` and `::<...>` form, lifetimes, array sizes, and the shared type lists.

TTH-002 section 13.9 fixes the closed type grammar; isolating it from the former parser_expr.cpp unit keeps every hot translation unit under the CEP-0 line bound while all Parser members stay declared once in parser.hpp.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_types.cpp`. On failure it does the following,
without any silent fallback: an unknown type start emits parse_expected_token and returns a type_error slot; malformed generic lists surface parse_invalid_generic_argument through expect_gt; a missing array bracket or fn-type arrow emits the matching parse_* diagnostic so no failure yields a silent default.

**Preconditions.** the parser core seeded the interner so builtin spellings carry names.hpp ids; canonical_lifetime_id is defined in hot/parser/parser_decls.cpp and declared here; parse_path_id, make_prefixed_id, and parse_effects_clause are Parser members defined in sibling units.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(type tokens) with recursion bounded by k_max_parse_depth; one arena node per type and one cell per list member; no heap traffic.

**Failure paths.** an unknown type start emits parse_expected_token and returns a type_error slot; malformed generic lists surface parse_invalid_generic_argument through expect_gt; a missing array bracket or fn-type arrow emits the matching parse_* diagnostic so no failure yields a silent default.

**Evidence.** type-shape, lifetime, array-size, and nested-generic cases of tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** an unknown type start emits parse_expected_token and returns a type_error slot; malformed generic lists surface parse_invalid_generic_argument through expect_gt; a missing array bracket or fn-type arrow emits the matching parse_* diagnostic so no failure yields a silent default. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the parser core seeded the interner so builtin spellings carry names.hpp ids; canonical_lifetime_id is defined in hot/parser/parser_decls.cpp and declared here; parse_path_id, make_prefixed_id, and parse_effects_clause are Parser members defined in sibling units.

