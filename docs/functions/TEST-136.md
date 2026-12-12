# TEST-136

proves dependency-ordered registration: the first listed file may use a pub struct of a later file when it imports the module, and the same reference without the import reports name_not_imported.

Source: `tests/unit/sema/multifile_test.cpp`.

## Tier 1: Beginner

proves dependency-ordered registration: the first listed file may use a pub struct of a later file when it imports the module, and the same reference without the import reports name_not_imported.

signatures canonicalize during registration, so the checker must register imported modules first; without that order the row would report type_unknown.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/multifile_test.cpp`. On failure it does the following,
without any silent fallback: the ordered row failing, or the unimported row lacking name_visibility, aborts via assert.

**Preconditions.** the struct type is referenced in a signature so canonicalization happens at registration time.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** four parses and two program checks.

**Failure paths.** the ordered row failing, or the unimported row lacking name_visibility, aborts via assert.

**Evidence.** the assertions below; listed in kProgramCases and run by main().

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** the ordered row failing, or the unimported row lacking name_visibility, aborts via assert. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the struct type is referenced in a signature so canonicalization happens at registration time.

