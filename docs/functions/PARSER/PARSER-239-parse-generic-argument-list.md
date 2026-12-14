# PARSER-239-parse-generic-argument-list

Parses a `<...>` generic argument list, splitting `>>` on close.

Source: `hot/parser/parser_types.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses a `<...>` generic argument list, splitting `>>` on close.

generic argument lists close one angle bracket at a time and split adjacent '>>' tokens, so the list owns its own recovery loop instead of every caller repeating it.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_types.cpp`. On failure it does the following,
without any silent fallback: a malformed close emits parse_expected_token through expect_gt and returns the collected arguments.

**Preconditions.** the caller checked for the opening `<`.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(arguments).

**Failure paths.** a malformed close emits parse_expected_token through expect_gt and returns the collected arguments.

**Evidence.** PAR-009 nested-generic cases.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a malformed close emits parse_expected_token through expect_gt and returns the collected arguments. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a malformed close emits parse_expected_token through expect_gt and returns the collected arguments.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the caller checked for the opening `<`.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the caller checked for the opening `<`.

