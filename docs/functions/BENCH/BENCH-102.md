# BENCH-102

lexes the whole corpus once with a fresh interner and sink over the shared arena.

Source: `benches/hot/lexer_bench.cpp`. Domain: `BENCH`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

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

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** reports ok=false when the interner cannot reserve; diagnostics are counted into errors for the caller's exit decision. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   reports ok=false when the interner cannot reserve; diagnostics are counted into errors for the caller's exit decision.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the arena has room for one more interner table set and the corpus string decode buffers.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the arena has room for one more interner table set and the corpus string decode buffers.

