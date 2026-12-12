# TEST-103

proves the ref-spelled reference pattern and the open-ended range are rejected with parse_invalid_pattern.

Source: `tests/unit/parser/parser_cases.cpp`.

## Tier 1: Beginner

proves the ref-spelled reference pattern and the open-ended range are rejected with parse_invalid_pattern.

the ref spelling and open-ended range stay outside the grammar by name.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/parser/parser_cases.cpp`. On failure it does the following,
without any silent fallback: an accepted ref pattern or open range aborts via assert.

**Preconditions.** one parse per session; the parser owns its interner.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two small-fixture parses.

**Failure paths.** an accepted ref pattern or open range aborts via assert.

**Evidence.** the assertions below; listed in kCheckCases and run by main().

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** an accepted ref pattern or open range aborts via assert. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   one parse per session; the parser owns its interner.

