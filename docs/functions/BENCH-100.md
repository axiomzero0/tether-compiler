# BENCH-100

appends one line shape with pool entries selected by the line index.

Source: `benches/hot/lexer_bench.cpp`.

## Tier 1: Beginner

appends one line shape with pool entries selected by the line index.

the corpus must be a pure function of the line index so every build produces identical bytes without a random source.

**Inputs and outputs.** The contract comes from the source comment block of
`benches/hot/lexer_bench.cpp`. On failure it does the following,
without any silent fallback: none; unknown placeholder codes copy through verbatim.

**Preconditions.** the shape contains only ASCII and well-formed $-placeholders.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(shape bytes).

**Failure paths.** none; unknown placeholder codes copy through verbatim.

**Evidence.** byte-identical corpora across builds.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; unknown placeholder codes copy through verbatim. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the shape contains only ASCII and well-formed $-placeholders.

