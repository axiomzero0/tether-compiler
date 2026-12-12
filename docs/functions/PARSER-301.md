# PARSER-301

Skips tokens until a statement or item boundary, always making progress.

Source: `hot/parser/parser_diag.cpp`.

## Tier 1: Beginner

Skips tokens until a statement or item boundary, always making progress.

Recovery that stops on an unconsumed boundary token loops forever at the caller; forcing one advance on zero progress keeps every recovery bounded (TTH-002 section 15.2).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_diag.cpp`. On failure it does the following,
without any silent fallback: none; the bound is one forced token per call.

**Preconditions.** at_end() is reliable for the current token stream.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(tokens skipped).

**Failure paths.** none; the bound is one forced token per call.

**Evidence.** recovery and top-level rejection cases of the parser suite.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; the bound is one forced token per call. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   at_end() is reliable for the current token stream.

