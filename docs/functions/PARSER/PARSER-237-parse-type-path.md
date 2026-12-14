# PARSER-237-parse-type-path

Parses a type path with optional generic arguments in `<...>` or postfix `::<...>` form.

Source: `hot/parser/parser_types.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses a type path with optional generic arguments in `<...>` or postfix `::<...>` form.

Nominal paths are stored as one joined interned id with the argument list in TypeExpr::args.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_types.cpp`. On failure it does the following,
without any silent fallback: a malformed argument list emits parse_invalid_generic_argument and yields the path without arguments.

**Preconditions.** parse_path_id stopped before the argument bracket.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(path segments + arguments).

**Failure paths.** a malformed argument list emits parse_invalid_generic_argument and yields the path without arguments.

**Evidence.** generic type cases in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a malformed argument list emits parse_invalid_generic_argument and yields the path without arguments. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a malformed argument list emits parse_invalid_generic_argument and yields the path without arguments.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: parse_path_id stopped before the argument bracket.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: parse_path_id stopped before the argument bracket.

