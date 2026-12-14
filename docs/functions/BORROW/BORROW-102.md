# BORROW-102

Builds the borrow shape of a checked sema type (method targets).

Source: `cold/sema/borrow.cpp`. Domain: `BORROW`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Builds the borrow shape of a checked sema type (method targets).

Self receivers have no written TypeExpr, so the receiver slot must

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow.cpp`. On failure it does the following,
without any silent fallback: unknown names yield the error shape, which is exempt from obligations to avoid diagnostic cascades.

**Preconditions.** the parser seeded the compiler vocabulary so primitive spellings carry builtin::kType* ids.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(type expression size), memoized per TypeExpr node.

**Failure paths.** unknown names yield the error shape, which is exempt from obligations to avoid diagnostic cascades.

**Evidence.** shape-driven accept and reject cases of tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** unknown names yield the error shape, which is exempt from obligations to avoid diagnostic cascades. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   unknown names yield the error shape, which is exempt from obligations to avoid diagnostic cascades.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the parser seeded the compiler vocabulary so primitive spellings carry builtin::kType* ids.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the parser seeded the compiler vocabulary so primitive spellings carry builtin::kType* ids.

