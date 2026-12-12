# LEXER-106

maps one escape follower character to its decoded byte value.

Source: `hot/lexer/lexer_literal.cpp`.

## Tier 1: Beginner

maps one escape follower character to its decoded byte value.

string and char literals share one escape decoder so both scanning passes agree on width and value (TTH-002 section 5.6).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/lexer/lexer_literal.cpp`. On failure it does the following,
without any silent fallback: unsupported followers return false and leave decoded untouched; the caller emits lex_bad_escape.

**Preconditions.** the follower byte is inside the source bounds (callers check before calling).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) scan of at most kEscapeCount entries.

**Failure paths.** unsupported followers return false and leave decoded untouched; the caller emits lex_bad_escape.

**Evidence.** string escape and char escape cases of tests/unit/lexer/lexer_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** unsupported followers return false and leave decoded untouched; the caller emits lex_bad_escape. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the follower byte is inside the source bounds (callers check before calling).

