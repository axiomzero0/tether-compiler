# TEST-411

Removes one directory tree, ignoring failures.

Source: `tests/conformance/conformance_main.cpp`.

## Tier 1: Beginner

Removes one directory tree, ignoring failures.

cases must clean up their /tmp artifacts even when an assert path never ran.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: none; a failed removal leaves an empty directory under /tmp at worst.

**Preconditions.** the path was created by unique_temp_dir of the same run or is already gone.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one remove_all attempt per call.

**Failure paths.** none; a failed removal leaves an empty directory under /tmp at worst.

**Evidence.** used by every verification profile row of this suite.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; a failed removal leaves an empty directory under /tmp at worst. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the path was created by unique_temp_dir of the same run or is already gone.

