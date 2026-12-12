# TEST-1

Name-resolution hook mapping a builder name id to text owned by the parser's interner.

Source: `tests/unit/ir/tir_test.cpp`.

## Tier 1: Beginner

Name-resolution hook mapping a builder name id to text owned by the parser's interner.

The builder has no other source for primitive spellings, method names, and repr text.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/ir/tir_test.cpp`. On failure it does the following,
without any silent fallback: returns false for a null interner, a bad id, or empty text, leaving the slot unset.

**Preconditions.** the context pointer is the parser's lexer::Interner and ids run 1..size.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) per lookup.

**Failure paths.** returns false for a null interner, a bad id, or empty text, leaving the slot unset.

**Evidence.** wired by Pipeline::build via set_name_text_resolver for every case in tir_cases.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns false for a null interner, a bad id, or empty text, leaving the slot unset. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the context pointer is the parser's lexer::Interner and ids run 1..size.

