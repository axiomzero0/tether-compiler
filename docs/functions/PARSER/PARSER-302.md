# PARSER-302

Appends one node to the arena-backed list as a linked cell.

Source: `hot/parser/parser.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Appends one node to the arena-backed list as a linked cell.

CEP-0 forbids std::vector, so variable-length child lists are built as cells then flattened by finish.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser.cpp`. On failure it does the following,
without any silent fallback: returns false when the arena cannot supply a cell; the caller reports driver_capacity_exceeded once.

**Preconditions.** item outlives the list (arena order guarantees this).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one 16-byte arena bump per push; O(1).

**Failure paths.** returns false when the arena cannot supply a cell; the caller reports driver_capacity_exceeded once.

**Evidence.** every parser unit test that produces child lists.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns false when the arena cannot supply a cell; the caller reports driver_capacity_exceeded once. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns false when the arena cannot supply a cell; the caller reports driver_capacity_exceeded once.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: item outlives the list (arena order guarantees this).
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: item outlives the list (arena order guarantees this).

