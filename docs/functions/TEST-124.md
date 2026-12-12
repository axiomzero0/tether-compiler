# TEST-124

asserts the sink holds no diagnostic at all, printing everything seen first.

Source: `tests/unit/verify/verify_test.cpp`.

## Tier 1: Beginner

asserts the sink holds no diagnostic at all, printing everything seen first.

accept cases must prove the front end is clean, and a bare assert would hide the reason.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/verify/verify_test.cpp`. On failure it does the following,
without any silent fallback: a failing assert aborts the binary after listing the unexpected diagnostics.

**Preconditions.** the sink records diagnostics in emission order.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one scan plus one printf per diagnostic.

**Failure paths.** a failing assert aborts the binary after listing the unexpected diagnostics.

**Evidence.** the accept cases of this program.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a failing assert aborts the binary after listing the unexpected diagnostics. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the sink records diagnostics in emission order.

