# SEMA-203

Resolves a type name to its canonical nominal or primitive form.

Source: `cold/sema/typecheck_types.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Resolves a type name to its canonical nominal or primitive form.

Struct literals and aggregate construction need the declared type object before field checking.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_types.cpp`. On failure it does the following,
without any silent fallback: returns null for names that resolve to no type; the caller reports the diagnostic with its own range.

**Preconditions.** declaration registration preceded the lookup; generic instantiations carry explicit arguments.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** linear scans bounded by module size plus one pool scan per new type.

**Failure paths.** returns null for names that resolve to no type; the caller reports the diagnostic with its own range.

**Evidence.** struct-literal and aggregate tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns null for names that resolve to no type; the caller reports the diagnostic with its own range. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns null for names that resolve to no type; the caller reports the diagnostic with its own range.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: declaration registration preceded the lookup; generic instantiations carry explicit arguments.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: declaration registration preceded the lookup; generic instantiations carry explicit arguments.

