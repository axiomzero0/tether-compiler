# TEST-423

proves the --stop-after=lex stage boundary: a clean program stops at the lex summary without producing a codegen artifact and a lex-only error names exactly its lex diagnostic with no parse noise.

Source: `tests/conformance/conformance_main.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves the --stop-after=lex stage boundary: a clean program stops at the lex summary without producing a codegen artifact and a lex-only error names exactly its lex diagnostic with no parse noise.

the parser consumes tokens lazily, so the lex stop needs its own complete token pass; without it the flag fell through to full codegen and lex errors surfaced mixed with parse recovery records (TTH-002 section 15 stage summaries).

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a missing stage summary, a produced output artifact, or one non-lex diagnostic in the error file aborts through the assert contract.

**Preconditions.** run_source writes artifacts only when codegen runs; the sink receives every record of the pass.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two lex passes plus one file-stat check.

**Failure paths.** a missing stage summary, a produced output artifact, or one non-lex diagnostic in the error file aborts through the assert contract.

**Evidence.** the "stage lex ok" summary and the isolated lex_invalid_suffix record.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing stage summary, a produced output artifact, or one non-lex diagnostic in the error file aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing stage summary, a produced output artifact, or one non-lex diagnostic in the error file aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: run_source writes artifacts only when codegen runs; the sink receives every record of the pass.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: run_source writes artifacts only when codegen runs; the sink receives every record of the pass.

