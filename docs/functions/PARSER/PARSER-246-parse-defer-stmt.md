# PARSER-246-parse-defer-stmt

Parses `defer [captures] expression ;` into a DeferStmt with its capture arrays.

Source: `hot/parser/parser_flow.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses `defer [captures] expression ;` into a DeferStmt with its capture arrays.

defer is a statement with an optional bracketed capture list, so the capture arrays ride the dedicated DeferStmt node.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_flow.cpp`. On failure it does the following,
without any silent fallback: a missing semicolon emits parse_missing_semicolon; capture-list failures surface through the list parser.

**Preconditions.** the bracket capture form is unambiguous directly after the defer keyword.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(captures + action).

**Failure paths.** a missing semicolon emits parse_missing_semicolon; capture-list failures surface through the list parser.

**Evidence.** defer-capture case in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing semicolon emits parse_missing_semicolon; capture-list failures surface through the list parser. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing semicolon emits parse_missing_semicolon; capture-list failures surface through the list parser.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the bracket capture form is unambiguous directly after the defer keyword.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the bracket capture form is unambiguous directly after the defer keyword.

