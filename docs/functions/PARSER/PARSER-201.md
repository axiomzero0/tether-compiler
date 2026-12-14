# PARSER-201

Parses any type expression: reference, raw pointer, array, slice, tuple, unit, never, function type with effects, dyn trait, Self, and paths with generic arguments.

Source: `hot/parser/parser_types.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses any type expression: reference, raw pointer, array, slice, tuple, unit, never, function type with effects, dyn trait, Self, and paths with generic arguments.

TTH-002 section 13.9 fixes the closed type grammar; missing components yield type_error slots, never silent defaults.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_types.cpp`. On failure it does the following,
without any silent fallback: an unknown type start emits parse_expected_token and returns type_error; a missing array bracket or fn-type effects emits the matching parse_* diagnostic.

**Preconditions.** generic arguments after a type path use `<...>` or the postfix `::<...>` form; both are accepted and documented.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(type tokens); recursion bounded by k_max_parse_depth.

**Failure paths.** an unknown type start emits parse_expected_token and returns type_error; a missing array bracket or fn-type effects emits the matching parse_* diagnostic.

**Evidence.** type-shape cases in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** an unknown type start emits parse_expected_token and returns type_error; a missing array bracket or fn-type effects emits the matching parse_* diagnostic. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   an unknown type start emits parse_expected_token and returns type_error; a missing array bracket or fn-type effects emits the matching parse_* diagnostic.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: generic arguments after a type path use `<...>` or the postfix `::<...>` form; both are accepted and documented.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: generic arguments after a type path use `<...>` or the postfix `::<...>` form; both are accepted and documented.

