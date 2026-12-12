# PARSER-241-parse-pattern-endpoint

Arena-backed growable list of interned ids used by struct pattern field names.

Source: `hot/parser/parser_pattern_fields.cpp`.

## Tier 1: Beginner

Arena-backed growable list of interned ids used by struct pattern field names.

CEP-0 forbids std containers; pattern field names are variable length.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_pattern_fields.cpp`. On failure it does the following,
without any silent fallback: push returns false on arena exhaustion; finish returns null for an empty list.

**Preconditions.** same arena for cells and the finished array.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one 16-byte bump per push, one array per finish.

**Failure paths.** push returns false on arena exhaustion; finish returns null for an empty list.

**Evidence.** struct-pattern cases in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** push returns false on arena exhaustion; finish returns null for an empty list. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   same arena for cells and the finished array.

