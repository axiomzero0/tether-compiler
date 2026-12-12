# BORROW-101

Walks module items into struct, enum, alias, and Drop-impl records.

Source: `cold/sema/borrow.cpp`.

## Tier 1: Beginner

Walks module items into struct, enum, alias, and Drop-impl records.

Copyability, field sensitivity, and the partial-move restriction need declaration facts the CheckedProgram does not pre-digest.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow.cpp`. On failure it does the following,
without any silent fallback: none; unrecognized items are ignored.

**Preconditions.** items are arena-allocated declaration nodes; mod_decl nesting is walked recursively.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(declarations).

**Failure paths.** none; unrecognized items are ignored.

**Evidence.** copy-attribute and Drop-impl cases of tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; unrecognized items are ignored. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   items are arena-allocated declaration nodes; mod_decl nesting is walked recursively.

