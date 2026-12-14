# BENCH-103

runs the warmup lex, times the measured lexes, and prints the deterministic summary block.

Source: `benches/hot/lexer_bench.cpp`. Domain: `BENCH`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

runs the warmup lex, times the measured lexes, and prints the deterministic summary block.

the bench evidence contract is one stable output block: corpus size, token count, error count, and best and median throughput.

**Inputs and outputs.** The contract comes from the source comment block of
`benches/hot/lexer_bench.cpp`. On failure it does the following,
without any silent fallback: returns nonzero when any lex fails to reserve, emits diagnostics, or disagrees on the token count.

**Preconditions.** steady_clock is monotonic; the process runs single-threaded.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one corpus build plus kRunCount+1 lexes.

**Failure paths.** returns nonzero when any lex fails to reserve, emits diagnostics, or disagrees on the token count.

**Evidence.** the printed summary block of this program.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns nonzero when any lex fails to reserve, emits diagnostics, or disagrees on the token count. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns nonzero when any lex fails to reserve, emits diagnostics, or disagrees on the token count.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: steady_clock is monotonic; the process runs single-threaded.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: steady_clock is monotonic; the process runs single-threaded.

