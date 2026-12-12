# BENCH-102

lexes the whole corpus once with a fresh interner and sink over the shared arena.

Source: `benches/hot/lexer_bench.cpp`.

## Tier 1: Beginner

lexes the whole corpus once with a fresh interner and sink over the shared arena.

one full lex is the measured unit; the interner reservation and the token scan are the same work a compiler run performs.

**Inputs and outputs.** The contract comes from the source comment block of
`benches/hot/lexer_bench.cpp`. On failure it does the following,
without any silent fallback: reports ok=false when the interner cannot reserve; diagnostics are counted into errors for the caller's exit decision.

**Preconditions.** the arena has room for one more interner table set and the corpus string decode buffers.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(corpus bytes) with arena-only allocation.

**Failure paths.** reports ok=false when the interner cannot reserve; diagnostics are counted into errors for the caller's exit decision.

**Evidence.** the tokens and errors fields of the summary block.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** reports ok=false when the interner cannot reserve; diagnostics are counted into errors for the caller's exit decision. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the arena has room for one more interner table set and the corpus string decode buffers.

