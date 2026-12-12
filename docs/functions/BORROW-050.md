# BORROW-050

Internal place, loan, and ownership tables plus the shared helper contracts of the borrow checker's translation units.

Source: `include/tether/sema/borrow_internal.hpp`.

## Tier 1: Beginner

Internal place, loan, and ownership tables plus the shared helper contracts of the borrow checker's translation units.

The checker is split across a state and construction unit and a dataflow walk unit; both share one deterministic abstract state (TTH-004 section 14).

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/sema/borrow_internal.hpp`. On failure it does the following,
without any silent fallback: none; the header declares contracts only; failures surface as diagnostics through the state sink.

**Preconditions.** one state per function walk; vectors inside the state are bounded by the place, slot, and loan budgets.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one arena allocation per interned place; vector growth bounded by budgets.

**Failure paths.** none; the header declares contracts only; failures surface as diagnostics through the state sink.

**Evidence.** unit tests tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; the header declares contracts only; failures surface as diagnostics through the state sink. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   one state per function walk; vectors inside the state are bounded by the place, slot, and loan budgets.

