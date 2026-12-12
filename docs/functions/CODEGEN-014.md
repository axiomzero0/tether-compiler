# CODEGEN-014

Constructs the emitter: one LLVM context and one deterministic target machine per emitter instance.

Source: `cold/codegen/llvm_emit_module.cpp`.

## Tier 1: Beginner

Constructs the emitter: one LLVM context and one deterministic target machine per emitter instance.

The context owns all type and constant pools for the module; the target machine pins the triple and data layout deterministically.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/codegen/llvm_emit_module.cpp`. On failure it does the following,
without any silent fallback: reports llvm_verification_failed-stage capacity failures through the sink when the target cannot initialize.

**Preconditions.** the native target was initialized (initialize_native_targets is idempotent).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one-time construction.

**Failure paths.** reports llvm_verification_failed-stage capacity failures through the sink when the target cannot initialize.

**Evidence.** emitter construction cases of tests/unit/codegen/codegen_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** reports llvm_verification_failed-stage capacity failures through the sink when the target cannot initialize. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the native target was initialized (initialize_native_targets is idempotent).

