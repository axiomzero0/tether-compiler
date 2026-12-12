# LEXER-002

Token kinds and the token record produced by the Tether lexer (TTH-002 sections 3 through 6).

Source: `include/tether/lexer/token.hpp`.

## Tier 1: Beginner

Token kinds and the token record produced by the Tether lexer (TTH-002 sections 3 through 6).

Parsing consumes a deterministic token stream; every literal carries its explicit type suffix because Tether has no default integer type (TTH-003).

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/lexer/token.hpp`. On failure it does the following,
without any silent fallback: none; value types only, malformed input becomes a diagnostic at lex time.

**Preconditions.** identifier and string bytes are interned and referenced by 32-bit ids.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** 24 bytes per token; no heap use per token.

**Failure paths.** none; value types only, malformed input becomes a diagnostic at lex time.

**Evidence.** lexer conformance tests LEX-001 through LEX-006.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; value types only, malformed input becomes a diagnostic at lex time. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   identifier and string bytes are interned and referenced by 32-bit ids.

