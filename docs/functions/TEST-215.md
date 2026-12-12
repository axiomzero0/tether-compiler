# TEST-215

A static declares global storage with an explicit type and resolves from a function body.

Source: `tests/unit/sema/typecheck_test.cpp`.

## Tier 1: Beginner

A static declares global storage with an explicit type and resolves from a function body.

TTH-016 statics must register as globals so returning COUNTER typechecks against the u64 return.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_test.cpp`. On failure it does the following,
without any silent fallback: expect_accept aborts if the static fails to resolve or the u64 return mismatches.

**Preconditions.** d_static marks the VarDecl with is_static.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one static, one function, one fixture.

**Failure paths.** expect_accept aborts if the static fails to resolve or the u64 return mismatches.

**Evidence.** the pass line "static_decl_accept" printed by this program's main.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** expect_accept aborts if the static fails to resolve or the u64 return mismatches. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   d_static marks the VarDecl with is_static.

