# TEST-412

Writes one text file completely.

Source: `tests/conformance/conformance_main.cpp`.

## Tier 1: Beginner

Writes one text file completely.

the Profile C rows feed verdict files to the gate and they must land whole before run_source starts.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a failed fopen, a short write, or a failed fclose aborts through the assert contract.

**Preconditions.** the parent directory exists.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(bytes).

**Failure paths.** a failed fopen, a short write, or a failed fclose aborts through the assert contract.

**Evidence.** the Profile C rows of this suite.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a failed fopen, a short write, or a failed fclose aborts through the assert contract. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the parent directory exists.

