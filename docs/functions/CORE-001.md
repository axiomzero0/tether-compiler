# CORE-001

Source position and range types shared by every compiler stage.

Source: `include/tether/core/source.hpp`.

## Tier 1: Beginner

Source position and range types shared by every compiler stage.

Diagnostics and verification reports must name exact byte, line, and column locations deterministically; the file field carries TTH-002 section 3.3 file identity so multi-file programs attribute every diagnostic to its source.

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/core/source.hpp`. On failure it does the following,
without any silent fallback: none; pure value types with no failure paths.

**Preconditions.** Source offsets fit in 32 bits (bounded by the input size limit of 256 MiB).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** trivially copyable value types; zero heap use.

**Failure paths.** none; pure value types with no failure paths.

**Evidence.** unit tests tests/unit/core/source_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; pure value types with no failure paths. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   Source offsets fit in 32 bits (bounded by the input size limit of 256 MiB).

