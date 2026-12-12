# LEXER-003

Lexer and byte interner over a UTF-8 source view (TTH-002 sections 2 through 6).

Source: `include/tether/lexer/lexer.hpp`.

## Tier 1: Beginner

Lexer and byte interner over a UTF-8 source view (TTH-002 sections 2 through 6).

The parser requires a deterministic, bounded token stream with source positions and interned text.

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/lexer/lexer.hpp`. On failure it does the following,
without any silent fallback: emits lex_* diagnostics through the sink and continues to end_of_file; never throws, never allocates after reserve.

**Preconditions.** source bytes are valid UTF-8 overall; invalid bytes are rejected with lex_unknown_character; identifiers are ASCII-only per TTH-002.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(source bytes) single pass; O(1) per token; interner is a bounded open-addressing table reserved at construction.

**Failure paths.** emits lex_* diagnostics through the sink and continues to end_of_file; never throws, never allocates after reserve.

**Evidence.** conformance tests LEX-001 through LEX-006; bench benches/hot/lexer_bench.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits lex_* diagnostics through the sink and continues to end_of_file; never throws, never allocates after reserve. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   source bytes are valid UTF-8 overall; invalid bytes are rejected with lex_unknown_character; identifiers are ASCII-only per TTH-002.

