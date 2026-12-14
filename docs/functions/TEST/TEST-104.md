# TEST-104

proves nesting well under the depth bound parses cleanly and nesting past the bound reports parse_depth_exceeded while the parse still finishes with a module.

Source: `tests/unit/parser/parser_cases.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves nesting well under the depth bound parses cleanly and nesting past the bound reports parse_depth_exceeded while the parse still finishes with a module.

depth bounds must fail soft: a named diagnostic and a finished module.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/parser/parser_cases.cpp`. On failure it does the following,
without any silent fallback: a crash or missing parse_depth_exceeded aborts via assert.

**Preconditions.** limits.hpp budgets bound the deep fixtures and admit the safe one.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** three bounded nested fixtures of 400-600 levels.

**Failure paths.** a crash or missing parse_depth_exceeded aborts via assert.

**Evidence.** the assertions below; listed in kCheckCases and run by main().

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a crash or missing parse_depth_exceeded aborts via assert. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a crash or missing parse_depth_exceeded aborts via assert.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: limits.hpp budgets bound the deep fixtures and admit the safe one.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: limits.hpp budgets bound the deep fixtures and admit the safe one.

