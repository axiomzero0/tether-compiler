# PARSER-244-parse-match-arm

Parses a match expression: scrutinee, `{`, arms with optional `if` guards and block bodies, subject to the soft arm cap.

Source: `hot/parser/parser_control.cpp`.

## Tier 1: Beginner

Parses a match expression: scrutinee, `{`, arms with optional `if` guards and block bodies, subject to the soft arm cap.

PAR-006 requires the incomplete-match diagnostic and recovery to the next arm.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_control.cpp`. On failure it does the following,
without any silent fallback: a missing brace or arrow emits parse_incomplete_match; beyond k_match_arm_soft_cap emits parse_nested_limit; malformed arms recover via recover_match_arm.

**Preconditions.** the scrutinee is parsed without struct literals so `{` always starts the arms.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(arms x arm size).

**Failure paths.** a missing brace or arrow emits parse_incomplete_match; beyond k_match_arm_soft_cap emits parse_nested_limit; malformed arms recover via recover_match_arm.

**Evidence.** PAR-006 and match-arm cases in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing brace or arrow emits parse_incomplete_match; beyond k_match_arm_soft_cap emits parse_nested_limit; malformed arms recover via recover_match_arm. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the scrutinee is parsed without struct literals so `{` always starts the arms.

