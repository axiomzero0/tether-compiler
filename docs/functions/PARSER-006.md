# PARSER-006

Value bundle produced by capture-list parsing for closures and defer statements.

Source: `include/tether/parser/parser.hpp`.

## Tier 1: Beginner

Value bundle produced by capture-list parsing for closures and defer statements.

Capture lists carry parallel name and mode arrays that the AST stores as separate fields.

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/parser/parser.hpp`. On failure it does the following,
without any silent fallback: none; value type; null arrays when the list is absent or arena allocation failed (capacity is reported by the parser).

**Preconditions.** arrays are arena-allocated and live as long as the parse tree.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two fixed-size local buffers during parsing, two arena arrays on completion.

**Failure paths.** none; value type; null arrays when the list is absent or arena allocation failed (capacity is reported by the parser).

**Evidence.** closure and defer capture cases in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; value type; null arrays when the list is absent or arena allocation failed (capacity is reported by the parser). There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   arrays are arena-allocated and live as long as the parse tree.

