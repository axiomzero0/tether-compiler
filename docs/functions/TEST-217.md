# TEST-217

Array indexing yields the element type and field access yields the declared field type.

Source: `tests/unit/sema/typecheck_test.cpp`.

## Tier 1: Beginner

Array indexing yields the element type and field access yields the declared field type.

TTH-003 place typing: arr[0] must be u32 and p.b must be u32 so the return typechecks.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_test.cpp`. On failure it does the following,
without any silent fallback: expect_accept aborts if either place type diverges from the declared field or element type.

**Preconditions.** the array literal length matches the declared length of three.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one struct, one array, one fixture.

**Failure paths.** expect_accept aborts if either place type diverges from the declared field or element type.

**Evidence.** the pass line "array_index_and_field_accept" printed by this program's main.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** expect_accept aborts if either place type diverges from the declared field or element type. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the array literal length matches the declared length of three.

