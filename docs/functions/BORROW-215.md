# BORROW-215

Walks one statement node and applies its ownership effect.

Source: `cold/sema/borrow_walk.cpp`.

## Tier 1: Beginner

Walks one statement node and applies its ownership effect.

Statements are the unit of effect application; the walk dispatches per kind deterministically.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow_walk.cpp`. On failure it does the following,
without any silent fallback: emits ownership diagnostics per statement contract.

**Preconditions.** expr_stmt wrappers carry their payload in lhs; let statements are VarDecl nodes.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(statement size x loans).

**Failure paths.** emits ownership diagnostics per statement contract.

**Evidence.** statement cases of tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits ownership diagnostics per statement contract. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   expr_stmt wrappers carry their payload in lhs; let statements are VarDecl nodes.

