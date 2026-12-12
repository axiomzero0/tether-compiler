# TEST-425

proves the payload-less enum-variant match compiles end to end and its IR compares the scrutinee against the declared discriminants.

Source: `tests/conformance/conformance_main.cpp`.

## Tier 1: Beginner

proves the payload-less enum-variant match compiles end to end and its IR compares the scrutinee against the declared discriminants.

qualified variant arms are the enum decision surface (TTH-003 section 8.3); the flat 0.1 name space resolves Color::Red to the declared variant, and lowering must emit the discriminant chain.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a nonzero exit, any diagnostic, or a missing discriminant comparison in the emitted IR aborts through the assert contract.

**Preconditions.** implicit discriminants count from zero; the emitted artifact is textual IR.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline run plus one file read.

**Failure paths.** a nonzero exit, any diagnostic, or a missing discriminant comparison in the emitted IR aborts through the assert contract.

**Evidence.** three icmp eq comparisons in the emitted IR of this fixture.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a nonzero exit, any diagnostic, or a missing discriminant comparison in the emitted IR aborts through the assert contract. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   implicit discriminants count from zero; the emitted artifact is textual IR.

