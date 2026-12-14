# PARSER-244-parse-match-arm

Parses one match arm: pattern, optional `if` guard, `=>`, and block body.

Source: `hot/parser/parser_control.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses one match arm: pattern, optional `if` guard, `=>`, and block body.

arms pair one pattern with an optional guard and a block body, and the shared shape lets the match loop recover per arm.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_control.cpp`. On failure it does the following,
without any silent fallback: a missing pattern or arrow emits parse_incomplete_match and returns null so the caller recovers.

**Preconditions.** the block body is wrapped in an expr_block node to fit MatchArm::body.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(arm tokens).

**Failure paths.** a missing pattern or arrow emits parse_incomplete_match and returns null so the caller recovers.

**Evidence.** match-arm and guard cases in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing pattern or arrow emits parse_incomplete_match and returns null so the caller recovers. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing pattern or arrow emits parse_incomplete_match and returns null so the caller recovers.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the block body is wrapped in an expr_block node to fit MatchArm::body.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the block body is wrapped in an expr_block node to fit MatchArm::body.

