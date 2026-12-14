# CODEGEN-015

Constructs the llvm::Module from TIR, runs the requested new-PM optimization pipeline, and verifies it when verify_ir is set.

Source: `cold/codegen/llvm_emit_module.cpp`. Domain: `CODEGEN`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Constructs the llvm::Module from TIR, runs the requested new-PM optimization pipeline, and verifies it when verify_ir is set.

The driver chains this after TIR construction; verification rejects malformed IR before any emission path runs.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/codegen/llvm_emit_module.cpp`. On failure it does the following,
without any silent fallback: returns null and emits lower_unsupported_construct or llvm_verification_failed; the returned module borrows the emitter context and must not outlive the emitter.

**Preconditions.** the TIR contract of include/tether/ir/tir.hpp holds for every instruction.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(instructions) plus LLVM pipeline time at the requested level.

**Failure paths.** returns null and emits lower_unsupported_construct or llvm_verification_failed; the returned module borrows the emitter context and must not outlive the emitter.

**Evidence.** all cases of tests/unit/codegen/codegen_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns null and emits lower_unsupported_construct or llvm_verification_failed; the returned module borrows the emitter context and must not outlive the emitter. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns null and emits lower_unsupported_construct or llvm_verification_failed; the returned module borrows the emitter context and must not outlive the emitter.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the TIR contract of include/tether/ir/tir.hpp holds for every instruction.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the TIR contract of include/tether/ir/tir.hpp holds for every instruction.

