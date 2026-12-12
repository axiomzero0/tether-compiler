# TEST-308

proves an if/else value join emits a phi node at the merge block at O0.

Source: `tests/unit/codegen/codegen_test.cpp`.

## Tier 1: Beginner

proves an if/else value join emits a phi node at the merge block at O0.

the join-cell protocol must materialize the merged value as one phi at the merge point before any optimization rewrites it.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/codegen/codegen_test.cpp`. On failure it does the following,
without any silent fallback: the case fails when no i32 phi appears in the O0 emission.

**Preconditions.** the join program's branches return parameter values so the merge cannot be folded.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline run plus one file read.

**Failure paths.** the case fails when no i32 phi appears in the O0 emission.

**Evidence.** join-cell protocol of the TIR control lowering.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** the case fails when no i32 phi appears in the O0 emission. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the join program's branches return parameter values so the merge cannot be folded.

