# SEMA-215

Rejects impl methods whose effect or authority masks exceed the trait method's declared masks.

Source: `cold/sema/typecheck_decl.cpp`.

## Tier 1: Beginner

Rejects impl methods whose effect or authority masks exceed the trait method's declared masks.

Implementations narrow effects; widening breaks the caller's effect reasoning (TTH-007).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_decl.cpp`. On failure it does the following,
without any silent fallback: emits effect_missing for effect widening and effect_authority for authority widening.

**Preconditions.** the trait is registered; methods are matched by name id.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(impl methods x trait methods).

**Failure paths.** emits effect_missing for effect widening and effect_authority for authority widening.

**Evidence.** unsafe contract tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits effect_missing for effect widening and effect_authority for authority widening. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the trait is registered; methods are matched by name id.

