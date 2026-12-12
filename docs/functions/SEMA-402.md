# SEMA-402

Returns the validated dependency order of file ids.

Source: `cold/sema/multifile.cpp`.

## Tier 1: Beginner

Returns the validated dependency order of file ids.

Cross-file references are legal only through an explicit import of the defining module (TTH-002 section 2.3).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/multifile.cpp`. On failure it does the following,
without any silent fallback: none; the order always lists every file.

**Preconditions.** called after build.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1).

**Failure paths.** none; the order always lists every file.

**Evidence.** multifile order row.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; the order always lists every file. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   called after build.

