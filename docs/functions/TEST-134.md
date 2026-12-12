# TEST-134

proves program-wide name uniqueness: two files declaring the same top-level name report name_duplicate on the second registration.

Source: `tests/unit/sema/multifile_test.cpp`.

## Tier 1: Beginner

proves program-wide name uniqueness: two files declaring the same top-level name report name_duplicate on the second registration.

one flat name space with per-file visibility gates requires unique top-level names pending the TTH-002-OQ-001 freeze.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/multifile_test.cpp`. On failure it does the following,
without any silent fallback: duplicate names resolving cleanly aborts via assert.

**Preconditions.** both declarations are plain functions with identical names.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two parses and one program check.

**Failure paths.** duplicate names resolving cleanly aborts via assert.

**Evidence.** the assertions below; listed in kProgramCases and run by main().

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** duplicate names resolving cleanly aborts via assert. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   both declarations are plain functions with identical names.

