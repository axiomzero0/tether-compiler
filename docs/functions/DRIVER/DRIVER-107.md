# DRIVER-107

Tokenizes every compilation unit to end_of_file over the shared arena and interner.

Source: `cold/driver/driver.cpp`. Domain: `DRIVER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Tokenizes every compilation unit to end_of_file over the shared arena and interner.

The parser pulls tokens on demand, so a lex stop needs its own complete pass; every unit must be scanned so lex errors in later files surface (TTH-002 section 15 stage boundary).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/driver/driver.cpp`. On failure it does the following,
without any silent fallback: returns capacity when the token stream exceeds the lex-stop cap; lex diagnostics flow through the shared sink.

**Preconditions.** the arena and interner are reserved; file ids are the unit positions.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(total source bytes) in one pass per unit.

**Failure paths.** returns capacity when the token stream exceeds the lex-stop cap; lex diagnostics flow through the shared sink.

**Evidence.** the --stop-after=lex conformance rows.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns capacity when the token stream exceeds the lex-stop cap; lex diagnostics flow through the shared sink. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns capacity when the token stream exceeds the lex-stop cap; lex diagnostics flow through the shared sink.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the arena and interner are reserved; file ids are the unit positions.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the arena and interner are reserved; file ids are the unit positions.

