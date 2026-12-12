# TEST-301

proves byte-identical emission determinism for repeated runs at O0 and at O2.

Source: `tests/unit/codegen/codegen_test.cpp`.

## Tier 1: Beginner

proves byte-identical emission determinism for repeated runs at O0 and at O2.

TTH-005 amendment 1 requires deterministic compiler artifacts; identical inputs must produce identical bytes at every level.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/codegen/codegen_test.cpp`. On failure it does the following,
without any silent fallback: the case fails when two same-level emissions differ by any byte.

**Preconditions.** emission writes whole files that can be compared bytewise.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** four pipeline runs plus two file reads.

**Failure paths.** the case fails when two same-level emissions differ by any byte.

**Evidence.** determinism requirement of the build configuration chapter.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** the case fails when two same-level emissions differ by any byte. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   emission writes whole files that can be compared bytewise.

