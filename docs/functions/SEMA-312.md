# SEMA-312

Checks one statement and dispatches by node kind.

Source: `cold/sema/typecheck_pattern.cpp`.

## Tier 1: Beginner

Checks one statement and dispatches by node kind.

Statements are the only non-expression body forms; expression-kind statements flow through the same expression checker so effects and unused-value rules still apply.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_pattern.cpp`. On failure it does the following,
without any silent fallback: emits the diagnostics of the dispatched form.

**Preconditions.** statement nodes are var/const/static declarations, defer, blocks, or expression-shaped nodes (the parser lowers `expr;` to the expression node itself).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(statement size).

**Failure paths.** emits the diagnostics of the dispatched form.

**Evidence.** statement tests across typecheck and borrow suites.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits the diagnostics of the dispatched form. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   statement nodes are var/const/static declarations, defer, blocks, or expression-shaped nodes (the parser lowers `expr;` to the expression node itself).

