# TEST-114

proves digit separators, the three base prefixes, the closed escape set, nested block comments, the exact source position of the following literal, and the unsuffixed-string rejection.

Source: `tests/unit/parser/parser_cases.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves digit separators, the three base prefixes, the closed escape set, nested block comments, the exact source position of the following literal, and the unsuffixed-string rejection.

literal text fidelity and exact source positions must survive into the AST.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/parser/parser_cases.cpp`. On failure it does the following,
without any silent fallback: a wrong value, offset, or accepted unsuffixed string aborts.

**Preconditions.** block comments nest; escape decoding matches the lexer rules.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** three small-fixture parses.

**Failure paths.** a wrong value, offset, or accepted unsuffixed string aborts.

**Evidence.** the assertions below; listed in kCheckCases and run by main().

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a wrong value, offset, or accepted unsuffixed string aborts. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a wrong value, offset, or accepted unsuffixed string aborts.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: block comments nest; escape decoding matches the lexer rules.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: block comments nest; escape decoding matches the lexer rules.

