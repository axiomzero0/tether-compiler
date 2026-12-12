# SEMA-120

Maps a builtin primitive type name id to its TypeKind.

Source: `include/tether/sema/names.hpp`.

## Tier 1: Beginner

Maps a builtin primitive type name id to its TypeKind.

typing and borrow checking must agree on one id-to-kind map for builtin names.

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/sema/names.hpp`. On failure it does the following,
without any silent fallback: returns TypeKind::error for ids outside the primitive range; callers reject them.

**Preconditions.** the id names a compiler-reserved spelling seeded into the interner by the driver.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) switch dispatch.

**Failure paths.** returns TypeKind::error for ids outside the primitive range; callers reject them.

**Evidence.** the builtin-type cases of tests/unit/sema/typecheck_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns TypeKind::error for ids outside the primitive range; callers reject them. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the id names a compiler-reserved spelling seeded into the interner by the driver.

