# TEST-300

proves the hello program emits textual IR with the add signature, the checked-add intrinsic, the panic edge, and a typed return.

Source: `tests/unit/codegen/codegen_test.cpp`.

## Tier 1: Beginner

proves the hello program emits textual IR with the add signature, the checked-add intrinsic, the panic edge, and a typed return.

the two-function call shape is the reference lowering for checked arithmetic under the TTH-009 panic contract (declare-not-define) and TTH-003 checked add.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/codegen/codegen_test.cpp`. On failure it does the following,
without any silent fallback: the case fails when any required pattern is missing or the run does not succeed.

**Preconditions.** the pipeline emits deterministic textual IR at O0.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline run plus one file read.

**Failure paths.** the case fails when any required pattern is missing or the run does not succeed.

**Evidence.** TTH-003 section 8; TTH-009 panic contract.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** the case fails when any required pattern is missing or the run does not succeed. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the pipeline emits deterministic textual IR at O0.

