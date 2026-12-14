# BENCH-2

appends one line shape with pool entries selected by the line index.

Source: `benches/hot/parser_bench.cpp`. Domain: `BENCH`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

appends one line shape with pool entries selected by the line index.

the corpus must be a pure function of the line index so every build produces identical bytes without a random source; the item-wrapped shapes keep the Law 4 numbers comparable across builds.

**Inputs and outputs.** The contract comes from the source comment block of
`benches/hot/parser_bench.cpp`. On failure it does the following,
without any silent fallback: none; unknown placeholder codes copy through verbatim.

**Preconditions.** the shape contains only ASCII and well-formed $-placeholders.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(shape bytes).

**Failure paths.** none; unknown placeholder codes copy through verbatim.

**Evidence.** byte-identical corpora across builds and against the lexer bench.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** none; unknown placeholder codes copy through verbatim. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   none; unknown placeholder codes copy through verbatim.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the shape contains only ASCII and well-formed $-placeholders.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the shape contains only ASCII and well-formed $-placeholders.

