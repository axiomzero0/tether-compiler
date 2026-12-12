# VERIFY-112

Walks one conditional: the taken branch under the condition, the

Source: `cold/verify/verify_encode.cpp`.

## Tier 1: Beginner

Walks one conditional: the taken branch under the condition, the

Both branch outcomes must contribute their return paths and path

**Inputs and outputs.** The contract comes from the source comment block of
`cold/verify/verify_encode.cpp`. On failure it does the following,
without any silent fallback: marks the walk unsupported for missing or non-bool conditions

**Preconditions.** conditions are Bool terms; branch bodies are checker-accepted

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** bounded by the walk budgets across branches.

**Failure paths.** marks the walk unsupported for missing or non-bool conditions

**Evidence.** branch and return-path unit cases.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** marks the walk unsupported for missing or non-bool conditions There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   conditions are Bool terms; branch bodies are checker-accepted

