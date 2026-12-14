# PARSER-224

Parses a match expression: scrutinee, `{`, arms with optional `if` guards and block bodies, subject to the soft arm cap.

Source: `hot/parser/parser_control.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses a match expression: scrutinee, `{`, arms with optional `if` guards and block bodies, subject to the soft arm cap.

PAR-006 requires the incomplete-match diagnostic and recovery to the next arm.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_control.cpp`. On failure it does the following,
without any silent fallback: a missing brace or arrow emits parse_incomplete_match; beyond k_match_arm_soft_cap emits parse_nested_limit; malformed arms recover via recover_match_arm.

**Preconditions.** the scrutinee is parsed without struct literals so `{` always starts the arms.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(arms x arm size).

**Failure paths.** a missing brace or arrow emits parse_incomplete_match; beyond k_match_arm_soft_cap emits parse_nested_limit; malformed arms recover via recover_match_arm.

**Evidence.** PAR-006 and match-arm cases in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing brace or arrow emits parse_incomplete_match; beyond k_match_arm_soft_cap emits parse_nested_limit; malformed arms recover via recover_match_arm. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing brace or arrow emits parse_incomplete_match; beyond k_match_arm_soft_cap emits parse_nested_limit; malformed arms recover via recover_match_arm.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the scrutinee is parsed without struct literals so `{` always starts the arms.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the scrutinee is parsed without struct literals so `{` always starts the arms.

