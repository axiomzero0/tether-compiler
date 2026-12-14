# BORROW-211

Walks while, loop, and for forms with a fixed-point body pass.

Source: `cold/sema/borrow_walk.cpp`. Domain: `BORROW`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Walks while, loop, and for forms with a fixed-point body pass.

Loop back edges must converge; two passes with a conservative merge bound the analysis (TTH-004 section 11.3).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow_walk.cpp`. On failure it does the following,
without any silent fallback: none beyond the body walks.

**Preconditions.** loop bodies are parser-produced blocks; for-loop iteration bindings are let-like VarDecls in the body.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(body size x passes).

**Failure paths.** none beyond the body walks.

**Evidence.** loop initialization and move cases of tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** none beyond the body walks. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   none beyond the body walks.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: loop bodies are parser-produced blocks; for-loop iteration bindings are let-like VarDecls in the body.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: loop bodies are parser-produced blocks; for-loop iteration bindings are let-like VarDecls in the body.

