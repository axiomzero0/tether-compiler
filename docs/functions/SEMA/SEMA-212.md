# SEMA-212

Registers a type alias as a transparent name.

Source: `cold/sema/typecheck_decl.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Registers a type alias as a transparent name.

Aliases resolve to their target for equivalence; they introduce no new nominal identity.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_decl.cpp`. On failure it does the following,
without any silent fallback: emits reserved and duplicate diagnostics.

**Preconditions.** called once per alias in phase one; targets resolve inside the alias generic scope.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) plus canonicalization of the target.

**Failure paths.** emits reserved and duplicate diagnostics.

**Evidence.** alias tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits reserved and duplicate diagnostics. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits reserved and duplicate diagnostics.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: called once per alias in phase one; targets resolve inside the alias generic scope.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: called once per alias in phase one; targets resolve inside the alias generic scope.

