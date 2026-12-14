# BENCH-1

lexes the corpus once over the shared arena with a fresh interner and counting sink.

Source: `benches/hot/lexer_bench.cpp`. Domain: `BENCH`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

lexes the corpus once over the shared arena with a fresh interner and counting sink.

one full lex is the measured unit and the fresh interner is part of the measured cost.

**Inputs and outputs.** The contract comes from the source comment block of
`benches/hot/lexer_bench.cpp`. On failure it does the following,
without any silent fallback: reports ok=false when the interner cannot reserve; diagnostics count into errors.

**Preconditions.** the arena holds one more interner table; the corpus view outlives the call.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(corpus bytes) with arena-only allocation.

**Failure paths.** reports ok=false when the interner cannot reserve; diagnostics count into errors.

**Evidence.** the tokens and errors fields of the summary block.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** reports ok=false when the interner cannot reserve; diagnostics count into errors. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   reports ok=false when the interner cannot reserve; diagnostics count into errors.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the arena holds one more interner table; the corpus view outlives the call.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the arena holds one more interner table; the corpus view outlives the call.

