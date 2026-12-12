# TEST-112

proves bare unsafe blocks parse with the bare authority encoding while the authority-spelled form is currently rejected.

Source: `tests/unit/parser/parser_cases.cpp`.

## Tier 1: Beginner

proves bare unsafe blocks parse with the bare authority encoding while the authority-spelled form is currently rejected.

the bare-authority encoding is the only accepted unsafe spelling.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/parser/parser_cases.cpp`. On failure it does the following,
without any silent fallback: a wrong authority encoding or accepted unsafe(memory) aborts.

**Preconditions.** authority spellings encode in Expr::literal_kind.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two small-fixture parses.

**Failure paths.** a wrong authority encoding or accepted unsafe(memory) aborts.

**Evidence.** the assertions below; listed in kCheckCases and run by main().

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a wrong authority encoding or accepted unsafe(memory) aborts. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   authority spellings encode in Expr::literal_kind.

