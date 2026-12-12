# LEXER-103

reports one diagnostic for the range from the captured cursor to the current cursor and counts errors.

Source: `hot/lexer/lexer.cpp`.

## Tier 1: Beginner

reports one diagnostic for the range from the captured cursor to the current cursor and counts errors.

all lexer failures flow through the DiagSink interface with exact ranges; error_count() drives the pipeline failure decision (TTH-002 section 15.3).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/lexer/lexer.cpp`. On failure it does the following,
without any silent fallback: none; the sink receives the record and scanning continues.

**Preconditions.** sink_ was supplied at construction and outlives the lexer.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one sink call per diagnostic.

**Failure paths.** none; the sink receives the record and scanning continues.

**Evidence.** diagnostic-count assertions across tests/unit/lexer/lexer_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; the sink receives the record and scanning continues. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   sink_ was supplied at construction and outlives the lexer.

