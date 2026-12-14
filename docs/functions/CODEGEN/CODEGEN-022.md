# CODEGEN-022

Declares one TIR function's LLVM header (parameter types, return type, linkage, mangled symbol) and stores it in the function table.

Source: `cold/codegen/llvm_emit_module.cpp`. Domain: `CODEGEN`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Declares one TIR function's LLVM header (parameter types, return type, linkage, mangled symbol) and stores it in the function table.

Monomorphization mints instances at call sites, so a caller can precede its callee in module order; every header must exist before any body emits, or a forward call would look up a null table slot (TTH-014 section 9.6).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/codegen/llvm_emit_module.cpp`. On failure it does the following,
without any silent fallback: an unlowerable parameter or return type emits lower_unsupported_construct and returns false.

**Preconditions.** the TIR contract holds; the table was sized to module_.function_count by build().

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(parameters) per declaration.

**Failure paths.** an unlowerable parameter or return type emits lower_unsupported_construct and returns false.

**Evidence.** codegen_test direct-call cases; the generic-call conformance row (forward instance reference).

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** an unlowerable parameter or return type emits lower_unsupported_construct and returns false. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   an unlowerable parameter or return type emits lower_unsupported_construct and returns false.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the TIR contract holds; the table was sized to module_.function_count by build().
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the TIR contract holds; the table was sized to module_.function_count by build().

