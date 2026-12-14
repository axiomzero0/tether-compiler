# PARSER-116

Skips one bracketed attribute argument group and reports the byte offset of its closing parenthesis.

Source: `hot/parser/parser_decls_items.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Skips one bracketed attribute argument group and reports the byte offset of its closing parenthesis.

Argument payloads are preserved as raw source text, so scanning must balance nested delimiters without interpreting them.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_items.cpp`. On failure it does the following,
without any silent fallback: returns false at end of file with unbalanced delimiters; the caller emits parse_invalid_attribute.

**Preconditions.** the opening parenthesis was already consumed.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(argument tokens).

**Failure paths.** returns false at end of file with unbalanced delimiters; the caller emits parse_invalid_attribute.

**Evidence.** #[repr(packed(1))] and #[effects(io, alloc)] cases.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns false at end of file with unbalanced delimiters; the caller emits parse_invalid_attribute. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns false at end of file with unbalanced delimiters; the caller emits parse_invalid_attribute.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the opening parenthesis was already consumed.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the opening parenthesis was already consumed.

