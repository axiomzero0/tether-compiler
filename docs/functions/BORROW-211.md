# BORROW-211

Walks while, loop, and for forms with a fixed-point body pass.

Source: `cold/sema/borrow_walk.cpp`.

## Tier 1: Beginner

Walks while, loop, and for forms with a fixed-point body pass.

Loop back edges must converge; two passes with a conservative merge bound the analysis (TTH-004 section 11.3).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow_walk.cpp`. On failure it does the following,
without any silent fallback: none beyond the body walks.

**Preconditions.** loop bodies are parser-produced blocks; for-loop iteration bindings are let-like VarDecls in the body.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(body size x passes).

**Failure paths.** none beyond the body walks.

**Evidence.** loop initialization and move cases of tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none beyond the body walks. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   loop bodies are parser-produced blocks; for-loop iteration bindings are let-like VarDecls in the body.

