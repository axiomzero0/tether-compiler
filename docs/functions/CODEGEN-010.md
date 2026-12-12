# CODEGEN-010

Assembles the llvm::Module from TIR: extern declarations, functions with block-ordered instructions, the result-cell phi protocol, and the deterministic extern callee table.

Source: `include/tether/codegen/llvm_emit_internal.hpp`.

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

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** reports lower_unsupported_construct through the emitter sink; returns false on any unsupported construct. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   callee_id 0 on call_extern is tether_panic; externs are numbered from 1 in declaration order; call_direct indexes TirModule::functions.

