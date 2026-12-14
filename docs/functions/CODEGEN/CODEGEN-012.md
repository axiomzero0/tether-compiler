# CODEGEN-012

Lowers one TIR instruction onto LLVM IR per the documented opcode contract.

Source: `cold/codegen/llvm_emit.cpp`. Domain: `CODEGEN`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Lowers one TIR instruction onto LLVM IR per the documented opcode contract.

Every opcode has a fixed lowering shape; checked arithmetic produces result plus aux flag pairs feeding panic edges emitted by the TIR itself.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/codegen/llvm_emit.cpp`. On failure it does the following,
without any silent fallback: emits lower_unsupported_construct for unknown opcodes or missing operands.

**Preconditions.** operand values were defined by earlier instructions in the same function.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) per instruction.

**Failure paths.** emits lower_unsupported_construct for unknown opcodes or missing operands.

**Evidence.** per-opcode cases of tests/unit/codegen/codegen_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits lower_unsupported_construct for unknown opcodes or missing operands. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits lower_unsupported_construct for unknown opcodes or missing operands.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: operand values were defined by earlier instructions in the same function.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: operand values were defined by earlier instructions in the same function.

