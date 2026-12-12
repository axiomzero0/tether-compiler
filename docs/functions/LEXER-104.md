# LEXER-104

skips whitespace and line comments and consumes possibly nested block comments until the next token start or end of input.

Source: `hot/lexer/lexer.cpp`.

## Tier 1: Beginner

skips whitespace and line comments and consumes possibly nested block comments until the next token start or end of input.

comments are discarded after lexical analysis while nested block comments must balance before the token stream resumes (TTH-002 section 3.2, LEX-003).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/lexer/lexer.cpp`. On failure it does the following,
without any silent fallback: an unterminated block comment emits lex_unterminated_block_comment at the comment start and scanning resumes at end of input.

**Preconditions.** whitespace is space, tab, line feed, and carriage return; a lone carriage return counts as a line break.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(consumed bytes); comment nesting depth is bounded by source size.

**Failure paths.** an unterminated block comment emits lex_unterminated_block_comment at the comment start and scanning resumes at end of input.

**Evidence.** LEX-003 plus the comment cases of tests/unit/lexer/lexer_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** an unterminated block comment emits lex_unterminated_block_comment at the comment start and scanning resumes at end of input. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   whitespace is space, tab, line feed, and carriage return; a lone carriage return counts as a line break.

