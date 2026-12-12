# SEMA-200

Builds the canonical Type for a type expression with pointer-identity dedup and the bounded instantiation budget.

Source: `cold/sema/typecheck_types.cpp`.

## Tier 1: Beginner

Builds the canonical Type for a type expression with pointer-identity dedup and the bounded instantiation budget.

Every declared type must resolve to one arena object; generic instantiations are counted against core/limits.hpp.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_types.cpp`. On failure it does the following,
without any silent fallback: emits type_unknown, type_generic_argument_required, and type_mismatch.

**Preconditions.** declaration registration preceded canonicalization so nominal lookups resolve.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(type nodes) with one bounded pool scan per node.

**Failure paths.** emits type_unknown, type_generic_argument_required, and type_mismatch.

**Evidence.** canonical-type unit tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits type_unknown, type_generic_argument_required, and type_mismatch. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   declaration registration preceded canonicalization so nominal lookups resolve.

