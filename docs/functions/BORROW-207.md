# BORROW-207

Walks one expression in the given access mode, applying ownership effects.

Source: `cold/sema/borrow_walk_expr.cpp`.

## Tier 1: Beginner

Walks one expression in the given access mode, applying ownership effects.

Every value-producing construct must account for reads, moves, loans, and destruction it performs.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow_walk_expr.cpp`. On failure it does the following,
without any silent fallback: emits ownership diagnostics for violations; unknown constructs are read walks.

**Preconditions.** expression depth is bounded by the parser; walk_steps guards pathological nesting.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(expression size x loans).

**Failure paths.** emits ownership diagnostics for violations; unknown constructs are read walks.

**Evidence.** every acceptance and rejection case of tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits ownership diagnostics for violations; unknown constructs are read walks. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   expression depth is bounded by the parser; walk_steps guards pathological nesting.

