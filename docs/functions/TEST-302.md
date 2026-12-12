# TEST-302

proves the checked-add panic edge survives O0, O2, and O3 with an equal tether_panic occurrence count.

Source: `tests/unit/codegen/codegen_test.cpp`.

## Tier 1: Beginner

proves the checked-add panic edge survives O0, O2, and O3 with an equal tether_panic occurrence count.

TTH-005 amendment 6 keeps memory safety in the frontend and makes LLVM optimization correctness a backend requirement: no level may drop the observable panic edge of checked arithmetic.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/codegen/codegen_test.cpp`. On failure it does the following,
without any silent fallback: the case fails when any level loses the panic call or the counts differ across levels.

**Preconditions.** the externally visible add function keeps its checked edge at every level.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** three pipeline runs plus three file reads.

**Failure paths.** the case fails when any level loses the panic call or the counts differ across levels.

**Evidence.** TTH-005 amendments 5 and 6.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** the case fails when any level loses the panic call or the counts differ across levels. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the externally visible add function keeps its checked edge at every level.

