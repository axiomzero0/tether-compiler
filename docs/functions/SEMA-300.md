# SEMA-300

Types the copy, borrow, pointer, and layout intrinsics by name id with fixed arity.

Source: `cold/sema/typecheck_call.cpp`.

## Tier 1: Beginner

Types the copy, borrow, pointer, and layout intrinsics by name id with fixed arity.

Intrinsic contracts are closed in 0.1; each form has one deterministic signature.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_call.cpp`. On failure it does the following,
without any silent fallback: emits type_mismatch for arity and operand-shape violations; unsafe forms call check_unsafe_operation.

**Preconditions.** the callee name id is one of the intrinsic vocabulary ids.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(args) plus one pool scan for produced references.

**Failure paths.** emits type_mismatch for arity and operand-shape violations; unsafe forms call check_unsafe_operation.

**Evidence.** intrinsic typing tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits type_mismatch for arity and operand-shape violations; unsafe forms call check_unsafe_operation. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the callee name id is one of the intrinsic vocabulary ids.

