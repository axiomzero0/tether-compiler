# LEXER-101

interns one byte view: returns the existing id for equal text, otherwise stores the bytes and a chained entry in the reserved tables and returns the fresh id.

Source: `hot/lexer/interner.cpp`. Domain: `LEXER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

interns one byte view: returns the existing id for equal text, otherwise stores the bytes and a chained entry in the reserved tables and returns the fresh id.

identical identifier, string, and lifetime text must share one storage location so token text ids can be compared and viewed cheaply.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/lexer/interner.cpp`. On failure it does the following,
without any silent fallback: returns k_invalid_id and sets exhausted_ when the interner was never reserved, the text exceeds k_max_string_bytes, the entry table is full, or the arena cannot hold the bytes; returns 0 for an empty view so zero keeps meaning no text.

**Preconditions.** text bytes remain valid only until copied; the arena passed here matches the reserve arena.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(text bytes) expected, one arena allocation per new entry.

**Failure paths.** returns k_invalid_id and sets exhausted_ when the interner was never reserved, the text exceeds k_max_string_bytes, the entry table is full, or the arena cannot hold the bytes; returns 0 for an empty view so zero keeps meaning no text.

**Evidence.** interner uniqueness, round-trip, and exhaustion cases of tests/unit/lexer/lexer_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns k_invalid_id and sets exhausted_ when the interner was never reserved, the text exceeds k_max_string_bytes, the entry table is full, or the arena cannot hold the bytes; returns 0 for an empty view so zero keeps meaning no text. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns k_invalid_id and sets exhausted_ when the interner was never reserved, the text exceeds k_max_string_bytes, the entry table is full, or the arena cannot hold the bytes; returns 0 for an empty view so zero keeps meaning no text.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: text bytes remain valid only until copied; the arena passed here matches the reserve arena.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: text bytes remain valid only until copied; the arena passed here matches the reserve arena.

