# PARSER-100

Parses a whole compilation unit into a Module of items with attributes and visibility.

Source: `hot/parser/parser.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses a whole compilation unit into a Module of items with attributes and visibility.

TTH-017 section 16 makes the compilation unit a sequence of attributed items; the module node carries has_errors for downstream stages.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser.cpp`. On failure it does the following,
without any silent fallback: unknown tokens emit parse_expected_token and recover; arena exhaustion stops the loop; has_errors reflects any parse diagnostic.

**Preconditions.** the arena and interner were reserved; the first token was primed by the constructor.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(items) dispatch plus per-item grammar cost; one Module node and one cell per item.

**Failure paths.** unknown tokens emit parse_expected_token and recover; arena exhaustion stops the loop; has_errors reflects any parse diagnostic.

**Evidence.** tests/unit/parser/parser_test.cpp PAR-001..PAR-010 and the item-form cases.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** unknown tokens emit parse_expected_token and recover; arena exhaustion stops the loop; has_errors reflects any parse diagnostic. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   unknown tokens emit parse_expected_token and recover; arena exhaustion stops the loop; has_errors reflects any parse diagnostic.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the arena and interner were reserved; the first token was primed by the constructor.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the arena and interner were reserved; the first token was primed by the constructor.

