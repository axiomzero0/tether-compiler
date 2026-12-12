# PARSER-211

Parses one pattern: or-patterns (top level), literal and range patterns, tuple, struct with field patterns, enum paths with payload, reference and &mut patterns, wildcard, bindings, and `x @ pattern`.

Source: `hot/parser/parser_patterns.cpp`.

## Tier 1: Beginner

Parses one pattern: or-patterns (top level), literal and range patterns, tuple, struct with field patterns, enum paths with payload, reference and &mut patterns, wildcard, bindings, and `x @ pattern`.

TTH-002 13.11 with the TTH-017 amendments fixes the closed pattern forms; ranges bind tighter than `|`.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_patterns.cpp`. On failure it does the following,
without any silent fallback: an unknown start emits parse_invalid_pattern and returns null without consuming; range patterns over non-endpoints emit parse_invalid_pattern.

**Preconditions.** an inclusive range is encoded by Pattern::is_mut on pattern_range nodes (parser-local encoding, documented contract gap).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(pattern tokens); recursion bounded by k_max_parse_depth.

**Failure paths.** an unknown start emits parse_invalid_pattern and returns null without consuming; range patterns over non-endpoints emit parse_invalid_pattern.

**Evidence.** pattern-form cases in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** an unknown start emits parse_invalid_pattern and returns null without consuming; range patterns over non-endpoints emit parse_invalid_pattern. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   an inclusive range is encoded by Pattern::is_mut on pattern_range nodes (parser-local encoding, documented contract gap).

