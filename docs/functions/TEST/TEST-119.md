# TEST-119

proves TTH-002 section 3.3 file identity: a parser constructed with a file id stamps that id into header and item positions.

Source: `tests/unit/parser/parser_module_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves TTH-002 section 3.3 file identity: a parser constructed with a file id stamps that id into header and item positions.

multi-file diagnostics must attribute every record to its source file, and positions are the only carrier.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/parser/parser_module_test.cpp`. On failure it does the following,
without any silent fallback: a zero or missing file stamp aborts via assert.

**Preconditions.** the file-stamped constructor overload forwards the id to the lexer cursor.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one small-fixture parse.

**Failure paths.** a zero or missing file stamp aborts via assert.

**Evidence.** the assertions below; listed in kModuleCases and run by main().

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a zero or missing file stamp aborts via assert. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a zero or missing file stamp aborts via assert.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the file-stamped constructor overload forwards the id to the lexer cursor.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the file-stamped constructor overload forwards the id to the lexer cursor.

