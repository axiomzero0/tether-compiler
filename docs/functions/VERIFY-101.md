# VERIFY-101

Writes the obligations directory: manifest.json plus one .smt2

Source: `cold/verify/verify_write.cpp`.

## Tier 1: Beginner

Writes the obligations directory: manifest.json plus one .smt2

Profile B reports generated obligations as retainable artifacts;

**Inputs and outputs.** The contract comes from the source comment block of
`cold/verify/verify_write.cpp`. On failure it does the following,
without any silent fallback: returns false when the directory or any file write fails; no

**Preconditions.** POSIX mkdir and fopen; no timestamps enter any artifact.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(manifest size) writes.

**Failure paths.** returns false when the directory or any file write fails; no

**Evidence.** manifest writing unit cases in tests/unit/verify/verify_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns false when the directory or any file write fails; no There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   POSIX mkdir and fopen; no timestamps enter any artifact.

