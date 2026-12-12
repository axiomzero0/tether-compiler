# TEST-131

proves a pub declaration referenced through an explicit import checks cleanly across files.

Source: `tests/unit/sema/multifile_test.cpp`.

## Tier 1: Beginner

proves a pub declaration referenced through an explicit import checks cleanly across files.

the accept row is the contract every rejection row is measured against.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/multifile_test.cpp`. On failure it does the following,
without any silent fallback: any diagnostic on the accept row aborts via assert.

**Preconditions.** one program fixture; the flat name space resolves plain identifiers.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two parses and one program check.

**Failure paths.** any diagnostic on the accept row aborts via assert.

**Evidence.** the assertions below; listed in kProgramCases and run by main().

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** any diagnostic on the accept row aborts via assert. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   one program fixture; the flat name space resolves plain identifiers.

