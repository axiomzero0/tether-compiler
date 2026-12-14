# TEST-38

The borrow stage rejects a type-clean program with the named ownership diagnostic.

Source: `tests/unit/sema/borrow_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

The borrow stage rejects a type-clean program with the named ownership diagnostic.

each rejection rule of TTH-004 must surface as its own diagnostic id.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/borrow_test.cpp`. On failure it does the following,
without any silent fallback: a failed assert aborts the binary (-UNDEBUG) after printing expected and seen ids.

**Preconditions.** the type checker accepted the fixture first, so only the borrow stage can reject.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one type-check pass and one borrow pass over a small fixture.

**Failure paths.** a failed assert aborts the binary (-UNDEBUG) after printing expected and seen ids.

**Evidence.** the rejection and id-presence asserts; listed in the case table of the test main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a failed assert aborts the binary (-UNDEBUG) after printing expected and seen ids. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a failed assert aborts the binary (-UNDEBUG) after printing expected and seen ids.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the type checker accepted the fixture first, so only the borrow stage can reject.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the type checker accepted the fixture first, so only the borrow stage can reject.

