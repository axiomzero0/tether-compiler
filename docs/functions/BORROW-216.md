# BORROW-216

Runs the ownership walk over every function of the checked program.

Source: `cold/sema/borrow_walk.cpp`.

## Tier 1: Beginner

Runs the ownership walk over every function of the checked program.

The driver calls exactly this entry; a nonzero error count blocks TIR construction (TTH-004 section 14.7).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow_walk.cpp`. On failure it does the following,
without any silent fallback: returns false when any ownership diagnostic was emitted.

**Preconditions.** the program comes from a successful TypeChecker::check run.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(statements x loans) per function.

**Failure paths.** returns false when any ownership diagnostic was emitted.

**Evidence.** the full borrow unit suite.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns false when any ownership diagnostic was emitted. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the program comes from a successful TypeChecker::check run.

