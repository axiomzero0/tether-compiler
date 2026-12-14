# PARSER-211

Parses one pattern atom: wildcard, literal endpoints, tuple, reference, mut binding, identifier paths with variant payload / struct fields / `@` binding.

Source: `hot/parser/parser_patterns.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses one pattern atom: wildcard, literal endpoints, tuple, reference, mut binding, identifier paths with variant payload / struct fields / `@` binding.

one atom switch owns every pattern head so or-patterns and ranges compose over a single well-formed unit.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_patterns.cpp`. On failure it does the following,
without any silent fallback: an unknown start emits parse_invalid_pattern and returns null without consuming (callers guarantee progress); malformed lists recover at their closing delimiter.

**Preconditions.** struct patterns and variant payloads consume their delimiters here; a single-element parenthesized pattern returns the inner pattern.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(pattern tokens).

**Failure paths.** an unknown start emits parse_invalid_pattern and returns null without consuming (callers guarantee progress); malformed lists recover at their closing delimiter.

**Evidence.** pattern-form cases in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** an unknown start emits parse_invalid_pattern and returns null without consuming (callers guarantee progress); malformed lists recover at their closing delimiter. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   an unknown start emits parse_invalid_pattern and returns null without consuming (callers guarantee progress); malformed lists recover at their closing delimiter.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: struct patterns and variant payloads consume their delimiters here; a single-element parenthesized pattern returns the inner pattern.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: struct patterns and variant payloads consume their delimiters here; a single-element parenthesized pattern returns the inner pattern.

