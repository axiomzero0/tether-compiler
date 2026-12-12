# SEMA-105

Checks a defer statement: action expression and positional capture modes.

Source: `cold/sema/typecheck_pattern.cpp`.

## Tier 1: Beginner

Checks a defer statement: action expression and positional capture modes.

Deferred cleanup registers an explicit ownership transfer with declared capture modes.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_pattern.cpp`. On failure it does the following,
without any silent fallback: emits type_mismatch for capture-count mismatches and non-copyable copy captures.

**Preconditions.** capture names appear as identifiers inside the action tree in walk order.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(action nodes + captures).

**Failure paths.** emits type_mismatch for capture-count mismatches and non-copyable copy captures.

**Evidence.** defer tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits type_mismatch for capture-count mismatches and non-copyable copy captures. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   capture names appear as identifiers inside the action tree in walk order.

