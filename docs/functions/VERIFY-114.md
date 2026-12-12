# VERIFY-114

Emits the define-fun of one overflow or trap predicate over two

Source: `cold/verify/verify_encode.cpp`.

## Tier 1: Beginner

Emits the define-fun of one overflow or trap predicate over two

The checked-arithmetic panic protocol (TIR contract,

**Inputs and outputs.** The contract comes from the source comment block of
`cold/verify/verify_encode.cpp`. On failure it does the following,
without any silent fallback: none; callers only request supported operation and sort pairs.

**Preconditions.** two's-complement bitvector semantics of SMT-LIB BitVec; the

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** constant text per definition.

**Failure paths.** none; callers only request supported operation and sort pairs.

**Evidence.** verification harness property P1; codegen checked-arithmetic

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; callers only request supported operation and sort pairs. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   two's-complement bitvector semantics of SMT-LIB BitVec; the

