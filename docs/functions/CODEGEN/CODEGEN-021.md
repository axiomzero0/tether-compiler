# CODEGEN-021

Mangles a monomorphized instance's symbol by appending one deterministic type tag per resolved generic argument.

Source: `cold/codegen/llvm_emit_module.cpp`. Domain: `CODEGEN`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Mangles a monomorphized instance's symbol by appending one deterministic type tag per resolved generic argument.

Two instances of one generic original share a source name but must never share an LLVM symbol; silent auto-renaming would hide a specialization gap, so the mangling is derived from the resolved TIR types themselves (kind, nominal id, array length) and is stable across rebuilds (TTH-014 section 9.6).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/codegen/llvm_emit_module.cpp`. On failure it does the following,
without any silent fallback: an error-typed argument mangles as the bare name, which the emitter's later type check rejects loudly.

**Preconditions.** name text resolves through the shared resolver hook; instance args carry no unresolvable shape at this point (TIR construction already substituted them).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(instance args) string building per instance emission.

**Failure paths.** an error-typed argument mangles as the bare name, which the emitter's later type check rejects loudly.

**Evidence.** codegen_test monomorphization cases; the generic_call_monomorphizes conformance row.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** an error-typed argument mangles as the bare name, which the emitter's later type check rejects loudly. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   an error-typed argument mangles as the bare name, which the emitter's later type check rejects loudly.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: name text resolves through the shared resolver hook; instance args carry no unresolvable shape at this point (TIR construction already substituted them).
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: name text resolves through the shared resolver hook; instance args carry no unresolvable shape at this point (TIR construction already substituted them).

