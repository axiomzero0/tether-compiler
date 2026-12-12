# SEMA-305

Types closure expressions with explicit capture modes and one optionally annotated parameter.

Source: `cold/sema/typecheck_expr.cpp`.

## Tier 1: Beginner

Types closure expressions with explicit capture modes and one optionally annotated parameter.

Captures are declared explicitly; copy captures require copyable types and parameters need annotations.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_expr.cpp`. On failure it does the following,
without any silent fallback: emits name_undefined for unknown captures, type_mismatch for non-copyable copy captures, and type_no_inference for unannotated parameters.

**Preconditions.** body is a Block; bind_pattern and as_type carry the single parameter when present.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(captures + body).

**Failure paths.** emits name_undefined for unknown captures, type_mismatch for non-copyable copy captures, and type_no_inference for unannotated parameters.

**Evidence.** closure tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits name_undefined for unknown captures, type_mismatch for non-copyable copy captures, and type_no_inference for unannotated parameters. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   body is a Block; bind_pattern and as_type carry the single parameter when present.

