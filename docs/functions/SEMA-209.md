# SEMA-209

Validates a function parameter list for duplicates, reserved names, lifetimes, and sized positions.

Source: `cold/sema/typecheck_decl.cpp`.

## Tier 1: Beginner

Validates a function parameter list for duplicates, reserved names, lifetimes, and sized positions.

Signatures are the ABI surface; every rule violation must be named here.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_decl.cpp`. On failure it does the following,
without any silent fallback: emits name_duplicate, parse_reserved_construct, type_missing_lifetime, type_unsized_local.

**Preconditions.** the function's generics were checked already.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(parameters x parameters) for duplicate detection, bounded by the parameter limit.

**Failure paths.** emits name_duplicate, parse_reserved_construct, type_missing_lifetime, type_unsized_local.

**Evidence.** unsized local tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits name_duplicate, parse_reserved_construct, type_missing_lifetime, type_unsized_local. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the function's generics were checked already.

