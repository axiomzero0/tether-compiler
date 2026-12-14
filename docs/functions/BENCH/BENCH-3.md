# BENCH-3

builds the synthetic corpus by cycling the line shapes until the byte budget is reached.

Source: `benches/hot/parser_bench.cpp`. Domain: `BENCH`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

builds the synthetic corpus by cycling the line shapes until the byte budget is reached.

a fixed, realistic mix of item classes at a fixed size makes parse throughput comparable across runs, machines, and against the lexer bench.

**Inputs and outputs.** The contract comes from the source comment block of
`benches/hot/parser_bench.cpp`. On failure it does the following,
without any silent fallback: none; the result is at most kCorpusBytes and always ends on a line boundary.

**Preconditions.** every expanded line is at most kMaxLineBytes so the loop terminates at the budget.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(kCorpusBytes).

**Failure paths.** none; the result is at most kCorpusBytes and always ends on a line boundary.

**Evidence.** the corpus_bytes field of the summary block.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** none; the result is at most kCorpusBytes and always ends on a line boundary. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   none; the result is at most kCorpusBytes and always ends on a line boundary.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: every expanded line is at most kMaxLineBytes so the loop terminates at the budget.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: every expanded line is at most kMaxLineBytes so the loop terminates at the budget.

