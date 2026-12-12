# TEST-304

proves IR verification is on by default and that disabling it still succeeds for a valid module.

Source: `tests/unit/codegen/codegen_test.cpp`.

## Tier 1: Beginner

proves IR verification is on by default and that disabling it still succeeds for a valid module.

verification is the emission safety net (TTH-005 backend boundary); the option must only skip the check, not change acceptance of valid modules.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/codegen/codegen_test.cpp`. On failure it does the following,
without any silent fallback: the case fails when either run does not return success.

**Preconditions.** the hello module is valid IR at O0.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two pipeline runs.

**Failure paths.** the case fails when either run does not return success.

**Evidence.** Options::verify_ir contract of the driver.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** the case fails when either run does not return success. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the hello module is valid IR at O0.

