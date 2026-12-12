# TEST-121

proves the unit order rules: a second module declaration, a module or import after items, and the import wildcard are named rejections, and late import recovery never reaches the header arrays.

Source: `tests/unit/parser/parser_module_test.cpp`.

## Tier 1: Beginner

proves the unit order rules: a second module declaration, a module or import after items, and the import wildcard are named rejections, and late import recovery never reaches the header arrays.

the compilation-unit grammar fixes [module_declaration], { import_declaration }, { top_level_declaration }; late or repeated header forms must be rejected by name.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/parser/parser_module_test.cpp`. On failure it does the following,
without any silent fallback: any late or repeated header form parsing cleanly, or a recovered import reaching the imports array, aborts via assert.

**Preconditions.** rejection rows assert exact diagnostic identity and count.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** six small-fixture parses.

**Failure paths.** any late or repeated header form parsing cleanly, or a recovered import reaching the imports array, aborts via assert.

**Evidence.** the assertions below; listed in kModuleCases and run by main().

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** any late or repeated header form parsing cleanly, or a recovered import reaching the imports array, aborts via assert. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   rejection rows assert exact diagnostic identity and count.

