# PARSER-225

Parses an unsafe block with optional authority: unsafe, unsafe(memory), unsafe(hardware), unsafe(privileged); the authority index rides Expr::literal_kind.

Source: `hot/parser/parser_flow.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses an unsafe block with optional authority: unsafe, unsafe(memory), unsafe(hardware), unsafe(privileged); the authority index rides Expr::literal_kind.

TTH-010 names the three authorities; names.hpp fixes the index encoding for sema.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_flow.cpp`. On failure it does the following,
without any silent fallback: an unknown authority emits parse_expected_token and the block keeps the bare authority; a missing body brace emits parse_missing_block_brace.

**Preconditions.** the authority word is an identifier compared by text.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(block).

**Failure paths.** an unknown authority emits parse_expected_token and the block keeps the bare authority; a missing body brace emits parse_missing_block_brace.

**Evidence.** unsafe-authority cases in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** an unknown authority emits parse_expected_token and the block keeps the bare authority; a missing body brace emits parse_missing_block_brace. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   an unknown authority emits parse_expected_token and the block keeps the bare authority; a missing body brace emits parse_missing_block_brace.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the authority word is an identifier compared by text.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the authority word is an identifier compared by text.

