# SEMA-009

Ownership, borrowing, initialization, and destruction verification over the checked program (TTH-004).

Source: `include/tether/sema/borrow.hpp`.

## Tier 1: Beginner

Ownership, borrowing, initialization, and destruction verification over the checked program (TTH-004).

Safe code must not produce undefined memory behavior; the checker enforces affine ownership, exclusive mutable access, definite initialization, and definite destruction on every path.

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/sema/borrow.hpp`. On failure it does the following,
without any silent fallback: emits borrow_*/move_*/use_* diagnostics; violations block lowering.

**Preconditions.** the type checker succeeded; function bodies are bounded by the parse depth limit; the parser interns the compiler vocabulary of sema/names.hpp so builtin callee ids below kFirstUserNameId are recognizable.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(statements x loans) per function with a fixed loan budget per function.

**Failure paths.** emits borrow_*/move_*/use_* diagnostics; violations block lowering.

**Evidence.** unit tests tests/unit/sema/borrow_test.cpp; adversarial ownership tests tests/conformance/.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits borrow_*/move_*/use_* diagnostics; violations block lowering. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the type checker succeeded; function bodies are bounded by the parse depth limit; the parser interns the compiler vocabulary of sema/names.hpp so builtin callee ids below kFirstUserNameId are recognizable.

