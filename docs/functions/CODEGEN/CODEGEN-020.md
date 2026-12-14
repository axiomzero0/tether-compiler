# CODEGEN-020

Declares tether_panic and every extern function into the module and fills the extern callee table.

Source: `cold/codegen/llvm_emit_module.cpp`. Domain: `CODEGEN`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Declares tether_panic and every extern function into the module and fills the extern callee table.

Extern callees must exist before call_extern lowers; the table indexes callee ids in declaration order.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/codegen/llvm_emit_module.cpp`. On failure it does the following,
without any silent fallback: emits lower_unsupported_construct and stops on the first extern parameter or return type that fails to lower.

**Preconditions.** callee_id 0 on call_extern is tether_panic; externs are numbered from 1 in declaration order.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(extern parameters).

**Failure paths.** emits lower_unsupported_construct and stops on the first extern parameter or return type that fails to lower.

**Evidence.** extern call cases of tests/unit/codegen/codegen_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits lower_unsupported_construct and stops on the first extern parameter or return type that fails to lower. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits lower_unsupported_construct and stops on the first extern parameter or return type that fails to lower.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: callee_id 0 on call_extern is tether_panic; externs are numbered from 1 in declaration order.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: callee_id 0 on call_extern is tether_panic; externs are numbered from 1 in declaration order.

