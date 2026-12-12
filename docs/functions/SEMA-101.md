# SEMA-101

Validates a struct declaration: names, generics, fields, self-reference, and copy attribute.

Source: `cold/sema/typecheck_decl.cpp`.

## Tier 1: Beginner

Validates a struct declaration: names, generics, fields, self-reference, and copy attribute.

Nominal identity, layout recursion, and self-referential storage are rejected here (TTH-004-OQ-003).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_decl.cpp`. On failure it does the following,
without any silent fallback: emits parse_reserved_construct, name_duplicate, shadowing, type_missing_lifetime, type_unsized_local, self_referential_struct, type_recursive_indirection.

**Preconditions.** called once per struct in phase one.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(fields^2) for duplicate detection plus O(fields) canonicalization.

**Failure paths.** emits parse_reserved_construct, name_duplicate, shadowing, type_missing_lifetime, type_unsized_local, self_referential_struct, type_recursive_indirection.

**Evidence.** nominal typing and recursion tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits parse_reserved_construct, name_duplicate, shadowing, type_missing_lifetime, type_unsized_local, self_referential_struct, type_recursive_indirection. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   called once per struct in phase one.

