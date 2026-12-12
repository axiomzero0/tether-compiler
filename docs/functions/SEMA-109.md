# SEMA-109

Dispatches one module item to its registration routine, tracking module nesting depth for visibility.

Source: `cold/sema/typecheck.cpp`.

## Tier 1: Beginner

Dispatches one module item to its registration routine, tracking module nesting depth for visibility.

Phase one walks every item exactly once in source order for deterministic diagnostics.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck.cpp`. On failure it does the following,
without any silent fallback: unknown item kinds are ignored; wildcard imports are rejected as reserved.

**Preconditions.** items are arena-allocated declaration nodes.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(item size).

**Failure paths.** unknown item kinds are ignored; wildcard imports are rejected as reserved.

**Evidence.** module walk tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** unknown item kinds are ignored; wildcard imports are rejected as reserved. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   items are arena-allocated declaration nodes.

