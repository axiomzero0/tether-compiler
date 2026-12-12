# BORROW-102

Builds the canonical shape of a type expression, resolving aliases with bounded depth and memoizing by source node.

Source: `cold/sema/borrow.cpp`.

## Tier 1: Beginner

Builds the canonical shape of a type expression, resolving aliases with bounded depth and memoizing by source node.

Copyability, obligation, and aggregate decisions need one deterministic shape vocabulary independent of the type checker's arena types.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/borrow.cpp`. On failure it does the following,
without any silent fallback: unknown names yield the error shape, which is exempt from obligations to avoid diagnostic cascades.

**Preconditions.** the parser seeded the compiler vocabulary so primitive spellings carry builtin::kType* ids.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(type expression size), memoized per TypeExpr node.

**Failure paths.** unknown names yield the error shape, which is exempt from obligations to avoid diagnostic cascades.

**Evidence.** shape-driven accept and reject cases of tests/unit/sema/borrow_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** unknown names yield the error shape, which is exempt from obligations to avoid diagnostic cascades. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the parser seeded the compiler vocabulary so primitive spellings carry builtin::kType* ids.

