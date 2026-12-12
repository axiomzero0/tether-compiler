# TEST-122

Runs parse and typecheck over the case source and returns the checked program without verdict assertions.

Source: `tests/unit/verify/verify_test.cpp`.

## Tier 1: Beginner

Runs parse and typecheck over the case source and returns the checked program without verdict assertions.

accept and reject cases share one front end; each case asserts the sink state it pins.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/verify/verify_test.cpp`. On failure it does the following,
without any silent fallback: a null module or a parse diagnostic aborts through the assert contract after printing what was seen.

**Preconditions.** the parser and checker outlive the returned program through the owned optional members.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one front-end pass over a small source.

**Failure paths.** a null module or a parse diagnostic aborts through the assert contract after printing what was seen.

**Evidence.** used by every case of this program.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a null module or a parse diagnostic aborts through the assert contract after printing what was seen. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the parser and checker outlive the returned program through the owned optional members.

