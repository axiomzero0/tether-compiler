# TEST-109

proves reserved constructs are rejected by name: var statements, compound assignment, the ?? operator, wildcard imports, and the macro/typeof reserved words.

Source: `tests/unit/parser/parser_cases.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves reserved constructs are rejected by name: var statements, compound assignment, the ?? operator, wildcard imports, and the macro/typeof reserved words.

removed constructs must stay rejected so the language subset cannot grow back.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/parser/parser_cases.cpp`. On failure it does the following,
without any silent fallback: an accepted var, ??, or wildcard import aborts via assert.

**Preconditions.** the lexer flags reserved words before the parser rejects them.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** seven small-fixture parses.

**Failure paths.** an accepted var, ??, or wildcard import aborts via assert.

**Evidence.** the assertions below; listed in kCheckCases and run by main().

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** an accepted var, ??, or wildcard import aborts via assert. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   an accepted var, ??, or wildcard import aborts via assert.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the lexer flags reserved words before the parser rejects them.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the lexer flags reserved words before the parser rejects them.

