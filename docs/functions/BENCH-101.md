# BENCH-101

builds the synthetic corpus by cycling the line shapes until the byte budget is reached.

Source: `benches/hot/lexer_bench.cpp`.

## Tier 1: Beginner

builds the synthetic corpus by cycling the line shapes until the byte budget is reached.

a fixed, realistic mix of token classes at a fixed size makes throughput comparable across runs and machines.

**Inputs and outputs.** The contract comes from the source comment block of
`benches/hot/lexer_bench.cpp`. On failure it does the following,
without any silent fallback: none; the result is at most kCorpusBytes and always ends on a line boundary.

**Preconditions.** every expanded line is at most kMaxLineBytes so the loop terminates at the budget.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(kCorpusBytes).

**Failure paths.** none; the result is at most kCorpusBytes and always ends on a line boundary.

**Evidence.** the corpus_bytes field of the summary block.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; the result is at most kCorpusBytes and always ends on a line boundary. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   every expanded line is at most kMaxLineBytes so the loop terminates at the budget.

