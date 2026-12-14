# BORROW-101

Walks module items into struct, enum, alias, and Drop-impl records.

Source: `cold/sema/borrow.cpp`. Domain: `BORROW`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Walks module items into struct, enum, alias, and Drop-impl records.

Copyability, field sensitivity, and the partial-move restriction need declaration facts the CheckedProgram does not pre-digest.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow.cpp`. On failure it does the following,
without any silent fallback: none; unrecognized items are ignored.

**Preconditions.** items are arena-allocated declaration nodes; mod_decl nesting is walked recursively.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(declarations).

**Failure paths.** none; unrecognized items are ignored.

**Evidence.** copy-attribute and Drop-impl cases of tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** none; unrecognized items are ignored. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   none; unrecognized items are ignored.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: items are arena-allocated declaration nodes; mod_decl nesting is walked recursively.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: items are arena-allocated declaration nodes; mod_decl nesting is walked recursively.

