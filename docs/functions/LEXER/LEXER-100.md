# LEXER-100

reserves the entry array and the power-of-two bucket array for at most max_entries interned texts from the arena and zeroes the buckets.

Source: `hot/lexer/interner.cpp`. Domain: `LEXER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

reserves the entry array and the power-of-two bucket array for at most max_entries interned texts from the arena and zeroes the buckets.

the lexer must know upfront that interning cannot grow without bound; every failure to reserve is a hard, visible capacity result (Law 7).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/lexer/interner.cpp`. On failure it does the following,
without any silent fallback: returns false when max_entries is zero, exceeds k_max_interner_entries, or either arena allocation fails; on failure the interner stays unusable and every later intern returns k_invalid_id.

**Preconditions.** called before any intern call; the arena outlives the interner.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(bucket count) zero-fill plus two arena allocations at reserve time.

**Failure paths.** returns false when max_entries is zero, exceeds k_max_interner_entries, or either arena allocation fails; on failure the interner stays unusable and every later intern returns k_invalid_id.

**Evidence.** interner reserve, round-trip, and exhaustion cases of tests/unit/lexer/lexer_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns false when max_entries is zero, exceeds k_max_interner_entries, or either arena allocation fails; on failure the interner stays unusable and every later intern returns k_invalid_id. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns false when max_entries is zero, exceeds k_max_interner_entries, or either arena allocation fails; on failure the interner stays unusable and every later intern returns k_invalid_id.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: called before any intern call; the arena outlives the interner.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: called before any intern call; the arena outlives the interner.

