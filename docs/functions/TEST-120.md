# TEST-120

proves TTH-002 section 3.3 file identity: a parser constructed with a file id stamps that id into header and item positions.

Source: `tests/unit/parser/parser_module_test.cpp`.

## Tier 1: Beginner

proves TTH-002 section 3.3 file identity: a parser constructed with a file id stamps that id into header and item positions.

multi-file diagnostics must attribute every record to its source file, and positions are the only carrier.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/parser/parser_module_test.cpp`. On failure it does the following,
without any silent fallback: a zero or missing file stamp aborts via assert.

**Preconditions.** the file-stamped constructor overload forwards the id to the lexer cursor.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one small-fixture parse.

**Failure paths.** a zero or missing file stamp aborts via assert.

**Evidence.** the assertions below; listed in kModuleCases and run by main().

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a zero or missing file stamp aborts via assert. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the file-stamped constructor overload forwards the id to the lexer cursor.

