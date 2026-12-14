# PARSER-303

Returns the current token, fetching the next lexer token when no split or peek is pending.

Source: `hot/parser/parser.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Returns the current token, fetching the next lexer token when no split or peek is pending.

Single-token cursor is the deterministic core of the recursive descent.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser.cpp`. On failure it does the following,
without any silent fallback: none; exhausted arenas still yield lexer tokens so recovery keeps working.

**Preconditions.** a pending split '>' half is replayed before new tokens are fetched.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1); one lexer call when the peek slot is empty.

**Failure paths.** none; exhausted arenas still yield lexer tokens so recovery keeps working.

**Evidence.** exercised by every parse case.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** none; exhausted arenas still yield lexer tokens so recovery keeps working. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   none; exhausted arenas still yield lexer tokens so recovery keeps working.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: a pending split '>' half is replayed before new tokens are fetched.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: a pending split '>' half is replayed before new tokens are fetched.

