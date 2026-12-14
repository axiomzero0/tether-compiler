# PARSER-123

Parses struct and union field lists over the shared field grammar with attributes, visibility, and mutability.

Source: `hot/parser/parser_decls_items.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses struct and union field lists over the shared field grammar with attributes, visibility, and mutability.

Structs and unions differ only in layout semantics, not field syntax; the field loop carries the attribute and visibility forms, so it lives beside the attribute grammar.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_items.cpp`. On failure it does the following,
without any silent fallback: a missing name, colon, or type emits the corresponding parse_* diagnostic; the list recovers at commas and the closing brace.

**Preconditions.** the opening brace was consumed by the caller.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(fields).

**Failure paths.** a missing name, colon, or type emits the corresponding parse_* diagnostic; the list recovers at commas and the closing brace.

**Evidence.** struct-decl and union-decl cases.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing name, colon, or type emits the corresponding parse_* diagnostic; the list recovers at commas and the closing brace. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing name, colon, or type emits the corresponding parse_* diagnostic; the list recovers at commas and the closing brace.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the opening brace was consumed by the caller.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the opening brace was consumed by the caller.

