# PARSER-114

Parses the trailing `effects { ... }` clause into the closed effect-bit mask.

Source: `hot/parser/parser_decls_fns.cpp`.

## Tier 1: Beginner

Parses the trailing `effects { ... }` clause into the closed effect-bit mask.

TTH-007-OQ-001 closes the effect vocabulary; unknown names are reported rather than masked in.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_fns.cpp`. On failure it does the following,
without any silent fallback: a missing keyword, brace, or known effect name emits parse_expected_token; the mask keeps the recognized bits.

**Preconditions.** the caller checked for the effects keyword; the keyword is consumed here.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(effect names).

**Failure paths.** a missing keyword, brace, or known effect name emits parse_expected_token; the mask keeps the recognized bits.

**Evidence.** PAR-003 and effects-clause cases in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing keyword, brace, or known effect name emits parse_expected_token; the mask keeps the recognized bits. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the caller checked for the effects keyword; the keyword is consumed here.

