# PARSER-117

Parses the visibility prefix: pub, pub(crate), pub(super), or pub(in path).

Source: `hot/parser/parser_decls.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses the visibility prefix: pub, pub(crate), pub(super), or pub(in path).

TTH-002-OQ-001 fixes the four visibility forms; the form occupies the low byte of the packed visibility word and the pub(in) path id the upper bits.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls.cpp`. On failure it does the following,
without any silent fallback: a malformed restriction emits parse_expected_token and yields the bare pub form.

**Preconditions.** the pub keyword is the current token and is consumed here.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(restriction tokens).

**Failure paths.** a malformed restriction emits parse_expected_token and yields the bare pub form.

**Evidence.** pub(crate), pub(super), and pub(in path) cases in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a malformed restriction emits parse_expected_token and yields the bare pub form. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a malformed restriction emits parse_expected_token and yields the bare pub form.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the pub keyword is the current token and is consumed here.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the pub keyword is the current token and is consumed here.

