# SEMA-113

Registers a local binding and rejects shadowing against every visible name.

Source: `cold/sema/typecheck.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Registers a local binding and rejects shadowing against every visible name.

Shadowing is prohibited anywhere in 0.1, including nested blocks and patterns (TTH-016-OQ-038).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck.cpp`. On failure it does the following,
without any silent fallback: emits shadowing when the name is already visible; the binding is still registered to avoid cascades.

**Preconditions.** names are unique per function because shadowing is rejected.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(visible bindings) linear scan; bounded by the function size.

**Failure paths.** emits shadowing when the name is already visible; the binding is still registered to avoid cascades.

**Evidence.** shadowing unit tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits shadowing when the name is already visible; the binding is still registered to avoid cascades. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits shadowing when the name is already visible; the binding is still registered to avoid cascades.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: names are unique per function because shadowing is rejected.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: names are unique per function because shadowing is rejected.

