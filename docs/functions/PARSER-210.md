# PARSER-210

Pattern grammar core of the parser: the top-level pattern form with ranges and or-patterns, and the pattern atom switch over wildcard, tuple, reference, mut binding, identifier paths with variant payloads and struct fields, `@` bindings, and literal endpoints. Range endpoints, struct-pattern fields, and irrefutability live in parser_pattern_fields.cpp.

Source: `hot/parser/parser_patterns.cpp`.

## Tier 1: Beginner

Pattern grammar core of the parser: the top-level pattern form with ranges and or-patterns, and the pattern atom switch over wildcard, tuple, reference, mut binding, identifier paths with variant payloads and struct fields, `@` bindings, and literal endpoints. Range endpoints, struct-pattern fields, and irrefutability live in parser_pattern_fields.cpp.

TTH-002 section 13.11 with the TTH-017 amendments fixes the closed pattern set; isolating it from the former parser_expr.cpp unit keeps every hot translation unit under the CEP-0 line bound.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_patterns.cpp`. On failure it does the following,
without any silent fallback: an unknown start emits parse_invalid_pattern and returns null without consuming; malformed member lists recover at their closing delimiter; irrefutability returns false for every kind it cannot prove, so let bindings never accept a refutable pattern silently.

**Preconditions.** pattern recursion is bounded by k_max_parse_depth; the endpoint, struct-field, and list parsers are Parser members defined in sibling translation units.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(pattern tokens); one arena node per pattern and one cell per list member.

**Failure paths.** an unknown start emits parse_invalid_pattern and returns null without consuming; malformed member lists recover at their closing delimiter; irrefutability returns false for every kind it cannot prove, so let bindings never accept a refutable pattern silently.

**Evidence.** pattern-form cases of tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** an unknown start emits parse_invalid_pattern and returns null without consuming; malformed member lists recover at their closing delimiter; irrefutability returns false for every kind it cannot prove, so let bindings never accept a refutable pattern silently. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   pattern recursion is bounded by k_max_parse_depth; the endpoint, struct-field, and list parsers are Parser members defined in sibling translation units.

