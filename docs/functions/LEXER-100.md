# LEXER-100

computes the FNV-1a 64-bit hash of a byte view for bucket selection.

Source: `hot/lexer/interner.cpp`.

## Tier 1: Beginner

computes the FNV-1a 64-bit hash of a byte view for bucket selection.

interner lookups need a deterministic allocation-free hash so repeated compiles produce identical interned ids.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/lexer/interner.cpp`. On failure it does the following,
without any silent fallback: none; pure computation with no failure path.

**Preconditions.** text bytes may be arbitrary UTF-8 or ASCII.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(text bytes).

**Failure paths.** none; pure computation with no failure path.

**Evidence.** interner determinism assertions in tests/unit/lexer/lexer_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; pure computation with no failure path. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   text bytes may be arbitrary UTF-8 or ASCII.

