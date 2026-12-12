# LEXER-102

scans the keyword table and yields the token kind with its reserved flag, or end_of_file when the text is no keyword.

Source: `hot/lexer/interner.cpp`.

## Tier 1: Beginner

scans the keyword table and yields the token kind with its reserved flag, or end_of_file when the text is no keyword.

identifier scanning must map reserved words to tokens and never to identifiers (TTH-002 section 4, TTH-017 section 16).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/lexer/interner.cpp`. On failure it does the following,
without any silent fallback: none for callers; unknown texts yield the end_of_file sentinel and leave the flag false.

**Preconditions.** reserved is a writable bool provided by the caller.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(table size) per call.

**Failure paths.** none for callers; unknown texts yield the end_of_file sentinel and leave the flag false.

**Evidence.** keyword coverage and reserved-rejection cases of tests/unit/lexer/lexer_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none for callers; unknown texts yield the end_of_file sentinel and leave the flag false. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   reserved is a writable bool provided by the caller.

