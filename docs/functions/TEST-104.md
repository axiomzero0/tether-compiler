# TEST-104

proves a file with four distinct malformations yields at least three diagnostics at strictly increasing positions and every item is still recovered.

Source: `tests/unit/parser/parser_cases.cpp`.

## Tier 1: Beginner

proves a file with four distinct malformations yields at least three diagnostics at strictly increasing positions and every item is still recovered.

recovery quality means distinct, ordered diagnostics and surviving items.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/parser/parser_cases.cpp`. On failure it does the following,
without any silent fallback: a collapsed diagnostic or dropped item aborts via assert.

**Preconditions.** the sink records every diagnostic with its source range.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one four-function fixture parse plus an O(errors) scan.

**Failure paths.** a collapsed diagnostic or dropped item aborts via assert.

**Evidence.** the assertions below; listed in kCheckCases and run by main().

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a collapsed diagnostic or dropped item aborts via assert. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the sink records every diagnostic with its source range.

