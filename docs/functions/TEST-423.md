# TEST-423

proves an inherent impl method call compiles end to end with the receiver as the first call argument.

Source: `tests/conformance/conformance_main.cpp`.

## Tier 1: Beginner

proves an inherent impl method call compiles end to end with the receiver as the first call argument.

methods resolve through the checked model's method table with the receiver filling the self slot (TTH-002 section 13.3, TTH-014); the emitted call must carry both the receiver and the explicit operand.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a nonzero exit, any diagnostic, or a missing direct call in the emitted IR aborts through the assert contract.

**Preconditions.** the emitted artifact is textual IR; the by-value receiver lowers to the receiver value.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline run plus one file read.

**Failure paths.** a nonzero exit, any diagnostic, or a missing direct call in the emitted IR aborts through the assert contract.

**Evidence.** call i32 @offset(i32 10, i32 5) in the emitted IR of this fixture.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a nonzero exit, any diagnostic, or a missing direct call in the emitted IR aborts through the assert contract. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the emitted artifact is textual IR; the by-value receiver lowers to the receiver value.

