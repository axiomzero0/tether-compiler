# CODEGEN-011

Emits one function's body: blocks in TIR order, instructions in TIR order, entry-hoisted semantics preserved.

Source: `cold/codegen/llvm_emit_module.cpp`. Domain: `CODEGEN`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Emits one function's body: blocks in TIR order, instructions in TIR order, entry-hoisted semantics preserved.

Deterministic emission requires a fixed walk order identical to the TIR construction order; the function's header must already exist from the declaration pass so forward calls (instances minted after their callers) resolve.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/codegen/llvm_emit_module.cpp`. On failure it does the following,
without any silent fallback: emits lower_unsupported_construct on unresolvable types or unknown opcodes.

**Preconditions.** block ids are dense from 0; value ids are unique per function; declare_function ran for every module function.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(instructions).

**Failure paths.** emits lower_unsupported_construct on unresolvable types or unknown opcodes.

**Evidence.** function emission cases of tests/unit/codegen/codegen_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits lower_unsupported_construct on unresolvable types or unknown opcodes. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits lower_unsupported_construct on unresolvable types or unknown opcodes.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: block ids are dense from 0; value ids are unique per function; declare_function ran for every module function.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: block ids are dense from 0; value ids are unique per function; declare_function ran for every module function.

