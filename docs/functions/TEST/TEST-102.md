# TEST-102

proves every accepted pattern form parses with its node kind: literal, negative literal, boolean, wildcard, guarded binding, mut binding, tuple, struct, path with payload, inclusive range, or, at-binding, and reference.

Source: `tests/unit/parser/parser_cases.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves every accepted pattern form parses with its node kind: literal, negative literal, boolean, wildcard, guarded binding, mut binding, tuple, struct, path with payload, inclusive range, or, at-binding, and reference.

downstream stages dispatch on pattern kinds; all thirteen forms must encode.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/parser/parser_cases.cpp`. On failure it does the following,
without any silent fallback: a wrong kind, flag, or payload field aborts via assert.

**Preconditions.** arms are indexed in source order; one parse per session.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(source) parse of a thirteen-arm fixture.

**Failure paths.** a wrong kind, flag, or payload field aborts via assert.

**Evidence.** the assertions below; listed in kCheckCases and run by main().

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a wrong kind, flag, or payload field aborts via assert. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a wrong kind, flag, or payload field aborts via assert.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: arms are indexed in source order; one parse per session.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: arms are indexed in source order; one parse per session.

