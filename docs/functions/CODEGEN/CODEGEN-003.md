# CODEGEN-003

Lowers TIR types onto LLVM types: scalars by width, references and pointers onto ptr, aggregates onto declared struct layouts, arrays and byte arrays.

Source: `include/tether/codegen/llvm_emit_internal.hpp`. Domain: `CODEGEN`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Lowers TIR types onto LLVM types: scalars by width, references and pointers onto ptr, aggregates onto declared struct layouts, arrays and byte arrays.

Layout must match the frontend LP64 model: char is 4 bytes (i32), enums 4 bytes (i32), isize/usize and all references 8 bytes (i64 / ptr); declared structs use llvm::StructType::create with the packed flag only when TirStruct::repr says packed.

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/codegen/llvm_emit_internal.hpp`. On failure it does the following,
without any silent fallback: returns null for types that cannot be materialized in value position (unknown struct without a size, error kinds); callers emit lower_unsupported_construct.

**Preconditions.** module struct entries carry complete field types, size, and alignment.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(fields) per struct, memoized per name id.

**Failure paths.** returns null for types that cannot be materialized in value position (unknown struct without a size, error kinds); callers emit lower_unsupported_construct.

**Evidence.** codegen_test struct natural and packed layout cases.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns null for types that cannot be materialized in value position (unknown struct without a size, error kinds); callers emit lower_unsupported_construct. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns null for types that cannot be materialized in value position (unknown struct without a size, error kinds); callers emit lower_unsupported_construct.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: module struct entries carry complete field types, size, and alignment.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: module struct entries carry complete field types, size, and alignment.

