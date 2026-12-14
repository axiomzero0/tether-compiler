# PARSER-250-parse-capture-list

Parses the bracket capture list `[name, move name, ref name, mut name]` used by defer and the move-all closure form.

Source: `hot/parser/parser_closure.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses the bracket capture list `[name, move name, ref name, mut name]` used by defer and the move-all closure form.

defer and the move-all closure form share one bracketed capture list, and the parallel mode and name arrays must be built identically for both.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_closure.cpp`. On failure it does the following,
without any silent fallback: a malformed item emits parse_expected_token and stops the list; counts above k_capture_list_limit stop with parse_nested_limit.

**Preconditions.** bare names capture by copy; arrays are arena-allocated parallel arrays.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(captures).

**Failure paths.** a malformed item emits parse_expected_token and stops the list; counts above k_capture_list_limit stop with parse_nested_limit.

**Evidence.** defer-capture case in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a malformed item emits parse_expected_token and stops the list; counts above k_capture_list_limit stop with parse_nested_limit. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a malformed item emits parse_expected_token and stops the list; counts above k_capture_list_limit stop with parse_nested_limit.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: bare names capture by copy; arrays are arena-allocated parallel arrays.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: bare names capture by copy; arrays are arena-allocated parallel arrays.

