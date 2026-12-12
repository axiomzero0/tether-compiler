# CODEGEN-020

Declares tether_panic and every extern function into the module and fills the extern callee table.

Source: `cold/codegen/llvm_emit_module.cpp`.

## Tier 1: Beginner

Declares tether_panic and every extern function into the module and fills the extern callee table.

Extern callees must exist before call_extern lowers; the table indexes callee ids in declaration order.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/codegen/llvm_emit_module.cpp`. On failure it does the following,
without any silent fallback: emits lower_unsupported_construct and stops on the first extern parameter or return type that fails to lower.

**Preconditions.** callee_id 0 on call_extern is tether_panic; externs are numbered from 1 in declaration order.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(extern parameters).

**Failure paths.** emits lower_unsupported_construct and stops on the first extern parameter or return type that fails to lower.

**Evidence.** extern call cases of tests/unit/codegen/codegen_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits lower_unsupported_construct and stops on the first extern parameter or return type that fails to lower. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   callee_id 0 on call_extern is tether_panic; externs are numbered from 1 in declaration order.

