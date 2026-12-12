# CODEGEN-015

Constructs the llvm::Module from TIR, runs the requested new-PM optimization pipeline, and verifies it when verify_ir is set.

Source: `cold/codegen/llvm_emit_module.cpp`.

## Tier 1: Beginner

Constructs the llvm::Module from TIR, runs the requested new-PM optimization pipeline, and verifies it when verify_ir is set.

The driver chains this after TIR construction; verification rejects malformed IR before any emission path runs.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/codegen/llvm_emit_module.cpp`. On failure it does the following,
without any silent fallback: returns null and emits lower_unsupported_construct or llvm_verification_failed; the returned module borrows the emitter context and must not outlive the emitter.

**Preconditions.** the TIR contract of include/tether/ir/tir.hpp holds for every instruction.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(instructions) plus LLVM pipeline time at the requested level.

**Failure paths.** returns null and emits lower_unsupported_construct or llvm_verification_failed; the returned module borrows the emitter context and must not outlive the emitter.

**Evidence.** all cases of tests/unit/codegen/codegen_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns null and emits lower_unsupported_construct or llvm_verification_failed; the returned module borrows the emitter context and must not outlive the emitter. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the TIR contract of include/tether/ir/tir.hpp holds for every instruction.

