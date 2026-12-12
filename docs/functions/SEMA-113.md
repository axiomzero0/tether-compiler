# SEMA-113

Registers a local binding and rejects shadowing against every visible name.

Source: `cold/sema/typecheck.cpp`.

## Tier 1: Beginner

Registers a local binding and rejects shadowing against every visible name.

Shadowing is prohibited anywhere in 0.1, including nested blocks and patterns (TTH-016-OQ-038).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck.cpp`. On failure it does the following,
without any silent fallback: emits shadowing when the name is already visible; the binding is still registered to avoid cascades.

**Preconditions.** names are unique per function because shadowing is rejected.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(visible bindings) linear scan; bounded by the function size.

**Failure paths.** emits shadowing when the name is already visible; the binding is still registered to avoid cascades.

**Evidence.** shadowing unit tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits shadowing when the name is already visible; the binding is still registered to avoid cascades. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   names are unique per function because shadowing is rejected.

