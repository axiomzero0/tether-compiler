# TEST-132

proves a pub declaration referenced without importing its module reports name_not_imported, and a non-pub target reports name_visibility even when imported.

Source: `tests/unit/sema/multifile_test.cpp`.

## Tier 1: Beginner

proves a pub declaration referenced without importing its module reports name_not_imported, and a non-pub target reports name_visibility even when imported.

imports are the only cross-module visibility channel; pub without import and private with import are the two boundary rejections.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/multifile_test.cpp`. On failure it does the following,
without any silent fallback: either boundary resolving cleanly, or a wrong diagnostic id, aborts via assert.

**Preconditions.** the defining files check first (no imports of their own).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** four parses and two program checks.

**Failure paths.** either boundary resolving cleanly, or a wrong diagnostic id, aborts via assert.

**Evidence.** the assertions below; listed in kProgramCases and run by main().

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** either boundary resolving cleanly, or a wrong diagnostic id, aborts via assert. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the defining files check first (no imports of their own).

