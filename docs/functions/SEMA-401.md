# SEMA-401

Emits one name-stage diagnostic for a multi-file header violation.

Source: `cold/sema/multifile.cpp`.

## Tier 1: Beginner

Emits one name-stage diagnostic for a multi-file header violation.

Header violations are name-resolution facts and share the name stage with the cross-file reference diagnostics.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/multifile.cpp`. On failure it does the following,
without any silent fallback: none beyond the sink's bounded storage.

**Preconditions.** the sink outlives the build call.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) per diagnostic.

**Failure paths.** none beyond the sink's bounded storage.

**Evidence.** multifile rejection rows.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none beyond the sink's bounded storage. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the sink outlives the build call.

