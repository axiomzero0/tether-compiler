# DRIVER-107

Tokenizes every compilation unit to end_of_file over the shared arena and interner.

Source: `cold/driver/driver.cpp`.

## Tier 1: Beginner

Tokenizes every compilation unit to end_of_file over the shared arena and interner.

The parser pulls tokens on demand, so a lex stop needs its own complete pass; every unit must be scanned so lex errors in later files surface (TTH-002 section 15 stage boundary).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/driver/driver.cpp`. On failure it does the following,
without any silent fallback: returns capacity when the token stream exceeds the lex-stop cap; lex diagnostics flow through the shared sink.

**Preconditions.** the arena and interner are reserved; file ids are the unit positions.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(total source bytes) in one pass per unit.

**Failure paths.** returns capacity when the token stream exceeds the lex-stop cap; lex diagnostics flow through the shared sink.

**Evidence.** the --stop-after=lex conformance rows.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns capacity when the token stream exceeds the lex-stop cap; lex diagnostics flow through the shared sink. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the arena and interner are reserved; file ids are the unit positions.

