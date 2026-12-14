# CODEGEN-010

Assembles the llvm::Module from TIR: extern declarations, functions with block-ordered instructions, the result-cell phi protocol, and the deterministic extern callee table.

Source: `include/tether/codegen/llvm_emit_internal.hpp`. Domain: `CODEGEN`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Assembles the llvm::Module from TIR: extern declarations, functions with block-ordered instructions, the result-cell phi protocol, and the deterministic extern callee table.

Emission order follows TIR order so identical TIR yields identical IR; the join-cell contract of tir.hpp lowers into phi nodes at merge blocks.

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/codegen/llvm_emit_internal.hpp`. On failure it does the following,
without any silent fallback: reports lower_unsupported_construct through the emitter sink; returns false on any unsupported construct.

**Preconditions.** callee_id 0 on call_extern is tether_panic; externs are numbered from 1 in declaration order; call_direct indexes TirModule::functions.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(instructions).

**Failure paths.** reports lower_unsupported_construct through the emitter sink; returns false on any unsupported construct.

**Evidence.** every case of tests/unit/codegen/codegen_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** reports lower_unsupported_construct through the emitter sink; returns false on any unsupported construct. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   reports lower_unsupported_construct through the emitter sink; returns false on any unsupported construct.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: callee_id 0 on call_extern is tether_panic; externs are numbered from 1 in declaration order; call_direct indexes TirModule::functions.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: callee_id 0 on call_extern is tether_panic; externs are numbered from 1 in declaration order; call_direct indexes TirModule::functions.

