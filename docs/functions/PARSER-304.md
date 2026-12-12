# PARSER-304

Returns the current token, fetching the next lexer token when no split or peek is pending.

Source: `hot/parser/parser.cpp`.

## Tier 1: Beginner

Returns the current token, fetching the next lexer token when no split or peek is pending.

Single-token cursor is the deterministic core of the recursive descent.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser.cpp`. On failure it does the following,
without any silent fallback: none; exhausted arenas still yield lexer tokens so recovery keeps working.

**Preconditions.** a pending split '>' half is replayed before new tokens are fetched.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1); one lexer call when the peek slot is empty.

**Failure paths.** none; exhausted arenas still yield lexer tokens so recovery keeps working.

**Evidence.** exercised by every parse case.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; exhausted arenas still yield lexer tokens so recovery keeps working. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   a pending split '>' half is replayed before new tokens are fetched.

