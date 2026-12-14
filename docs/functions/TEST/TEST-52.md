# TEST-52

Name-resolution hook mapping an engine or checker name id to text owned by the parser's interner.

Source: `tests/unit/verify/verify_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Name-resolution hook mapping an engine or checker name id to text owned by the parser's interner.

The verification engine spells parameters, payloads, and function names through the same resolver the driver installs.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/verify/verify_test.cpp`. On failure it does the following,
without any silent fallback: returns false for a null interner, a bad id, or empty text, leaving the slot unset.

**Preconditions.** the context pointer is the parser's lexer::Interner and ids run 1..size.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) per lookup.

**Failure paths.** returns false for a null interner, a bad id, or empty text, leaving the slot unset.

**Evidence.** wired by generate_manifest for every case of this program.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns false for a null interner, a bad id, or empty text, leaving the slot unset. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns false for a null interner, a bad id, or empty text, leaving the slot unset.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the context pointer is the parser's lexer::Interner and ids run 1..size.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the context pointer is the parser's lexer::Interner and ids run 1..size.

