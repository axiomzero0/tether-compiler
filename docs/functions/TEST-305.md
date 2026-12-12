# TEST-305

proves signed i32 checked add emits the signed overflow intrinsic and keeps the plain unsigned intrinsic out.

Source: `tests/unit/codegen/codegen_test.cpp`.

## Tier 1: Beginner

proves signed i32 checked add emits the signed overflow intrinsic and keeps the plain unsigned intrinsic out.

TTH-003 checked arithmetic must select the intrinsic by operand signedness; a signed add must never reuse the unsigned path.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/codegen/codegen_test.cpp`. On failure it does the following,
without any silent fallback: the case fails when the signed intrinsic is missing or the unsigned intrinsic appears.

**Preconditions.** i32 parameters lower to i32 with a checked add.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline run plus one file read.

**Failure paths.** the case fails when the signed intrinsic is missing or the unsigned intrinsic appears.

**Evidence.** TTH-003 section 8 checked arithmetic.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** the case fails when the signed intrinsic is missing or the unsigned intrinsic appears. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   i32 parameters lower to i32 with a checked add.

