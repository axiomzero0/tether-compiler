# SEMA-302

Types a method call: checked-arith, explicit conversion methods, impl methods, and trait-object methods.

Source: `cold/sema/typecheck_call.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Types a method call: checked-arith, explicit conversion methods, impl methods, and trait-object methods.

Receiver forms are explicit in impl signatures; arithmetic and conversion contracts are closed vocabularies.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_call.cpp`. On failure it does the following,
without any silent fallback: emits type_mismatch, type_generic_argument_required, name_undefined, and effect diagnostics.

**Preconditions.** the receiver expression was typeable; conversion targets arrive as explicit generic arguments.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(methods x impls) per call, bounded by module size.

**Failure paths.** emits type_mismatch, type_generic_argument_required, name_undefined, and effect diagnostics.

**Evidence.** method, arith, and conversion tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits type_mismatch, type_generic_argument_required, name_undefined, and effect diagnostics. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits type_mismatch, type_generic_argument_required, name_undefined, and effect diagnostics.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the receiver expression was typeable; conversion targets arrive as explicit generic arguments.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the receiver expression was typeable; conversion targets arrive as explicit generic arguments.

