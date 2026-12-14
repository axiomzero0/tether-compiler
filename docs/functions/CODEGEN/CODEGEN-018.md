# CODEGEN-018

Declares one llvm::StructType per module struct in TIR order with complete field types.

Source: `cold/codegen/llvm_emit_module.cpp`. Domain: `CODEGEN`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Declares one llvm::StructType per module struct in TIR order with complete field types.

Struct layouts must exist before any function body lowers; declaration order keeps names stable.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/codegen/llvm_emit_module.cpp`. On failure it does the following,
without any silent fallback: returns false when a field type fails to lower; callers emit lower_unsupported_construct.

**Preconditions.** module struct entries carry complete field types, size, and alignment.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(struct fields).

**Failure paths.** returns false when a field type fails to lower; callers emit lower_unsupported_construct.

**Evidence.** codegen_test struct natural and packed layout cases.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns false when a field type fails to lower; callers emit lower_unsupported_construct. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns false when a field type fails to lower; callers emit lower_unsupported_construct.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: module struct entries carry complete field types, size, and alignment.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: module struct entries carry complete field types, size, and alignment.

