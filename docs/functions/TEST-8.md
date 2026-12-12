# TEST-8

An if/else value join allocates one flagged result cell hoisted into the entry block, stores once per edge with the join-store flag, and the merge block opens with a single load of the cell.

Source: `tests/unit/ir/tir_cases.cpp`.

## Tier 1: Beginner

An if/else value join allocates one flagged result cell hoisted into the entry block, stores once per edge with the join-store flag, and the merge block opens with a single load of the cell.

Pins the join protocol: one flagged cell, flagged stores per edge, and a load in merge.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/ir/tir_cases.cpp`. On failure it does the following,
without any silent fallback: a failed assert aborts the binary before the case's pass line prints.

**Preconditions.** the merge block is identified as the one holding the single load instruction.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline pass over a two-line function body.

**Failure paths.** a failed assert aborts the binary before the case's pass line prints.

**Evidence.** the pass line "if_else_join_cell" printed by this program's main.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a failed assert aborts the binary before the case's pass line prints. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the merge block is identified as the one holding the single load instruction.

