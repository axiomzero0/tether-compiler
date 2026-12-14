# PARSER-210

Parses one pattern: or-patterns (top level), literal and range patterns, tuple, struct with field patterns, enum paths with payload, reference and &mut patterns, wildcard, bindings, and `x @ pattern`.

Source: `hot/parser/parser_patterns.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses one pattern: or-patterns (top level), literal and range patterns, tuple, struct with field patterns, enum paths with payload, reference and &mut patterns, wildcard, bindings, and `x @ pattern`.

TTH-002 13.11 with the TTH-017 amendments fixes the closed pattern forms; ranges bind tighter than `|`.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_patterns.cpp`. On failure it does the following,
without any silent fallback: an unknown start emits parse_invalid_pattern and returns null without consuming; range patterns over non-endpoints emit parse_invalid_pattern.

**Preconditions.** an inclusive range is encoded by Pattern::is_mut on pattern_range nodes (parser-local encoding, documented contract gap).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(pattern tokens); recursion bounded by k_max_parse_depth.

**Failure paths.** an unknown start emits parse_invalid_pattern and returns null without consuming; range patterns over non-endpoints emit parse_invalid_pattern.

**Evidence.** pattern-form cases in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** an unknown start emits parse_invalid_pattern and returns null without consuming; range patterns over non-endpoints emit parse_invalid_pattern. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   an unknown start emits parse_invalid_pattern and returns null without consuming; range patterns over non-endpoints emit parse_invalid_pattern.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: an inclusive range is encoded by Pattern::is_mut on pattern_range nodes (parser-local encoding, documented contract gap).
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: an inclusive range is encoded by Pattern::is_mut on pattern_range nodes (parser-local encoding, documented contract gap).

