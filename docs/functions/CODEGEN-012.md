# CODEGEN-012

Lowers one TIR instruction onto LLVM IR per the documented opcode contract.

Source: `cold/codegen/llvm_emit.cpp`.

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

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits lower_unsupported_construct for unknown opcodes or missing operands. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   operand values were defined by earlier instructions in the same function.

