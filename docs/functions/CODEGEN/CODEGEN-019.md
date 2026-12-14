# CODEGEN-019

Lowers one TIR type onto its LLVM value type: scalars by width, references onto ptr, aggregates onto declared layouts or byte arrays.

Source: `cold/codegen/llvm_emit_module.cpp`. Domain: `CODEGEN`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Lowers one TIR type onto its LLVM value type: scalars by width, references onto ptr, aggregates onto declared layouts or byte arrays.

The frontend LP64 model fixes widths; aggregates materialize through the declared struct layouts or byte-sized arrays.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/codegen/llvm_emit_module.cpp`. On failure it does the following,
without any silent fallback: returns nullptr for kinds that never reach value position in 0.1; callers emit lower_unsupported_construct.

**Preconditions.** array types carry a non-null element and nonzero length; sized struct records carry size_bytes.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) per scalar, O(fields) per declared struct, memoized per name id.

**Failure paths.** returns nullptr for kinds that never reach value position in 0.1; callers emit lower_unsupported_construct.

**Evidence.** codegen_test scalar, reference, array, and struct cases.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns nullptr for kinds that never reach value position in 0.1; callers emit lower_unsupported_construct. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns nullptr for kinds that never reach value position in 0.1; callers emit lower_unsupported_construct.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: array types carry a non-null element and nonzero length; sized struct records carry size_bytes.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: array types carry a non-null element and nonzero length; sized struct records carry size_bytes.

