# LINT-106

Validates a merged configuration tree and fills the typed Config.

Source: `tools/cep_lint/src/config.cpp`.

## Tier 1: Beginner

Validates a merged configuration tree and fills the typed Config.

The engine reads only typed data; validation failures must surface as bootstrap codes 4 through 8 (50.4).

**Inputs and outputs.** The contract comes from the source comment block of
`tools/cep_lint/src/config.cpp`. On failure it does the following,
without any silent fallback: returns false with the first bootstrap failure.

**Preconditions.** the tree came from parse_json.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(tree size) plus regex compiles.

**Failure paths.** returns false with the first bootstrap failure.

**Evidence.** bootstrap scenarios; the live configuration validates clean; CEP:ID: LINT-106

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns false with the first bootstrap failure. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the tree came from parse_json.

