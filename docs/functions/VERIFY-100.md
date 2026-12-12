# VERIFY-100

Walks every contracted function of the checked program and

Source: `cold/verify/verify_generate.cpp`.

## Tier 1: Beginner

Walks every contracted function of the checked program and

Profile B and C obligations must come from the same payload trees

**Inputs and outputs.** The contract comes from the source comment block of
`cold/verify/verify_generate.cpp`. On failure it does the following,
without any silent fallback: unencodable constructs, bound overruns, and functions without a

**Preconditions.** the checker accepted the program; every binding is explicitly

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one bounded walk per contracted function: at most 50 steps and 50

**Failure paths.** unencodable constructs, bound overruns, and functions without a

**Evidence.** tests/unit/verify/verify_test.cpp; the conformance profile

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** unencodable constructs, bound overruns, and functions without a There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the checker accepted the program; every binding is explicitly

