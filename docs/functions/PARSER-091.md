# PARSER-091

Dispatches one attributed, visibility-prefixed item to its declaration parser.

Source: `hot/parser/parser_decls.cpp`.

## Tier 1: Beginner

Dispatches one attributed, visibility-prefixed item to its declaration parser.

The item keyword is the single decision point of the compilation-unit and mod-body loops.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls.cpp`. On failure it does the following,
without any silent fallback: returns null for a token that cannot start an item without emitting anything; the caller emits parse_expected_token and recovers.

**Preconditions.** attributes and visibility were consumed by the caller; `unsafe` prefixes are resolved here for fn/trait/impl.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) dispatch plus the chosen item's grammar cost.

**Failure paths.** returns null for a token that cannot start an item without emitting anything; the caller emits parse_expected_token and recovers.

**Evidence.** every declaration case in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns null for a token that cannot start an item without emitting anything; the caller emits parse_expected_token and recovers. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   attributes and visibility were consumed by the caller; `unsafe` prefixes are resolved here for fn/trait/impl.

