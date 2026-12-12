# TEST-119

proves the unit header shape: module and import declarations land in the Module header fields with exact joined path text, and a headerless unit keeps zero paths.

Source: `tests/unit/parser/parser_module_test.cpp`.

## Tier 1: Beginner

proves the unit header shape: module and import declarations land in the Module header fields with exact joined path text, and a headerless unit keeps zero paths.

cross-file resolution keys on module_path_id and the imports array; their text fidelity is the parse contract (TTH-002 section 13.2).

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/parser/parser_module_test.cpp`. On failure it does the following,
without any silent fallback: a lost path id, wrong joined text, or a smuggled header form aborts via assert.

**Preconditions.** one parse per session; the parser interner resolves path text for exact-text checks.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** three small-fixture parses.

**Failure paths.** a lost path id, wrong joined text, or a smuggled header form aborts via assert.

**Evidence.** the assertions below; listed in kModuleCases and run by main().

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a lost path id, wrong joined text, or a smuggled header form aborts via assert. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   one parse per session; the parser interner resolves path text for exact-text checks.

