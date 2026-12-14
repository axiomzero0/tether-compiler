# PARSER-111

Parses the generic parameter list: type parameters with `+`-separated bounds, lifetime parameters, and const parameters.

Source: `hot/parser/parser_decls_types.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses the generic parameter list: type parameters with `+`-separated bounds, lifetime parameters, and const parameters.

TTH-002 section 13.5 fixes the three parameter kinds; lifetime ids must land on the canonical names.hpp lifetime range for sema.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_types.cpp`. On failure it does the following,
without any silent fallback: a malformed parameter emits parse_invalid_generic_argument and recovers at a comma or closing angle; nested `>>` is split by expect_gt.

**Preconditions.** the caller consumed nothing; the list is optional and returns null when absent.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(generic parameters + bounds).

**Failure paths.** a malformed parameter emits parse_invalid_generic_argument and recovers at a comma or closing angle; nested `>>` is split by expect_gt.

**Evidence.** generic-parameter cases in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a malformed parameter emits parse_invalid_generic_argument and recovers at a comma or closing angle; nested `>>` is split by expect_gt. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a malformed parameter emits parse_invalid_generic_argument and recovers at a comma or closing angle; nested `>>` is split by expect_gt.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the caller consumed nothing; the list is optional and returns null when absent.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the caller consumed nothing; the list is optional and returns null when absent.

