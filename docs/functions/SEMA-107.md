# SEMA-107

Runs both resolution phases, fills the checked program model, and reports success.

Source: `cold/sema/typecheck.cpp`.

## Tier 1: Beginner

Runs both resolution phases, fills the checked program model, and reports success.

Phase one registers declarations; phase two checks bodies; the model feeds the borrow checker and TIR builder.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck.cpp`. On failure it does the following,
without any silent fallback: returns false when any error was emitted; arena exhaustion reports driver_capacity_exceeded.

**Preconditions.** the module outlives the model; check() may be called again with a fresh module on the same arena.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(AST nodes) overall; model allocation is one arena block.

**Failure paths.** returns false when any error was emitted; arena exhaustion reports driver_capacity_exceeded.

**Evidence.** the full typecheck unit suite.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns false when any error was emitted; arena exhaustion reports driver_capacity_exceeded. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the module outlives the model; check() may be called again with a fresh module on the same arena.

