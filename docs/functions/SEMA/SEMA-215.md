# SEMA-215

Rejects impl methods whose effect or authority masks exceed the trait method's declared masks.

Source: `cold/sema/typecheck_decl.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Rejects impl methods whose effect or authority masks exceed the trait method's declared masks.

Implementations narrow effects; widening breaks the caller's effect reasoning (TTH-007).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_decl.cpp`. On failure it does the following,
without any silent fallback: emits effect_missing for effect widening and effect_authority for authority widening.

**Preconditions.** the trait is registered; methods are matched by name id.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(impl methods x trait methods).

**Failure paths.** emits effect_missing for effect widening and effect_authority for authority widening.

**Evidence.** effect lattice tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits effect_missing for effect widening and effect_authority for authority widening. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits effect_missing for effect widening and effect_authority for authority widening.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the trait is registered; methods are matched by name id.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the trait is registered; methods are matched by name id.

