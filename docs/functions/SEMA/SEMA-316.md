# SEMA-316

Types one payload-variant construction call (Enum::Variant(value)) against the declared payload.

Source: `cold/sema/typecheck_variant.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Types one payload-variant construction call (Enum::Variant(value)) against the declared payload.

Tagged-union construction is the payload enum's producing surface (TTH-003 section 8.3): the callee text is a qualified variant name, the arguments type against the variant's declared payload types, and the result is the enum's nominal type.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_variant.cpp`. On failure it does the following,
without any silent fallback: arity mismatches emit type_mismatch; the argument check emits its own diagnostics; a non-variant callee returns null so the ordinary callee path proceeds.

**Preconditions.** the callee is a qualified path whose left segment names the enum; enum registration completed in phase one.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(enums x variants) plus the argument checks.

**Failure paths.** arity mismatches emit type_mismatch; the argument check emits its own diagnostics; a non-variant callee returns null so the ordinary callee path proceeds.

**Evidence.** the payload-enum construction execution rows of tests/exec/hand/.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** arity mismatches emit type_mismatch; the argument check emits its own diagnostics; a non-variant callee returns null so the ordinary callee path proceeds. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   arity mismatches emit type_mismatch; the argument check emits its own diagnostics; a non-variant callee returns null so the ordinary callee path proceeds.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the callee is a qualified path whose left segment names the enum; enum registration completed in phase one.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the callee is a qualified path whose left segment names the enum; enum registration completed in phase one.

