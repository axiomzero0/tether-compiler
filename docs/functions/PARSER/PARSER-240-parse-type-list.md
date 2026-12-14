# PARSER-240-parse-type-list

Parses a comma-separated type list until a closing delimiter.

Source: `hot/parser/parser_types.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses a comma-separated type list until a closing delimiter.

tuple and fn-pointer types share one comma-separated member list, so a single loop keeps their recovery behavior identical.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_types.cpp`. On failure it does the following,
without any silent fallback: a malformed member emits its own diagnostic and stops the list.

**Preconditions.** the caller consumed the opening delimiter and consumes the closing one.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(members).

**Failure paths.** a malformed member emits its own diagnostic and stops the list.

**Evidence.** tuple and fn-pointer type cases.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a malformed member emits its own diagnostic and stops the list. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a malformed member emits its own diagnostic and stops the list.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the caller consumed the opening delimiter and consumes the closing one.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the caller consumed the opening delimiter and consumes the closing one.

