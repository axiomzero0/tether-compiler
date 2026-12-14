# CODEGEN-014

Constructs the emitter: one LLVM context and one deterministic target machine per emitter instance.

Source: `cold/codegen/llvm_emit_module.cpp`. Domain: `CODEGEN`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Constructs the emitter: one LLVM context and one deterministic target machine per emitter instance.

The context owns all type and constant pools for the module; the target machine pins the triple and data layout deterministically.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/codegen/llvm_emit_module.cpp`. On failure it does the following,
without any silent fallback: reports llvm_verification_failed-stage capacity failures through the sink when the target cannot initialize.

**Preconditions.** the native target was initialized (initialize_native_targets is idempotent).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one-time construction.

**Failure paths.** reports llvm_verification_failed-stage capacity failures through the sink when the target cannot initialize.

**Evidence.** emitter construction cases of tests/unit/codegen/codegen_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** reports llvm_verification_failed-stage capacity failures through the sink when the target cannot initialize. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   reports llvm_verification_failed-stage capacity failures through the sink when the target cannot initialize.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the native target was initialized (initialize_native_targets is idempotent).
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the native target was initialized (initialize_native_targets is idempotent).

