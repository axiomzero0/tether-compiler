# SEMA-400

Validates the module headers and imports of a multi-file program and computes the deterministic check order.

Source: `include/tether/sema/multifile.hpp`.

## Tier 1: Beginner

Validates the module headers and imports of a multi-file program and computes the deterministic check order.

Files must check in import-dependency order so signatures, field types, and global initializers see the declarations they import; ties break by ascending file id, and import cycles are named rejections.

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/sema/multifile.hpp`. On failure it does the following,
without any silent fallback: duplicate module paths, unknown or duplicate imports, self-imports, and import cycles emit their diagnostics exactly once per offending site.

**Preconditions.** the shared interner makes path ids comparable; a self-import is reported as module_unknown_import because a unit cannot import itself as a different module.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(files^2) worst case for validation and ordering.

**Failure paths.** duplicate module paths, unknown or duplicate imports, self-imports, and import cycles emit their diagnostics exactly once per offending site.

**Evidence.** multifile_test rows for every diagnostic and the order assertion.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** duplicate module paths, unknown or duplicate imports, self-imports, and import cycles emit their diagnostics exactly once per offending site. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the shared interner makes path ids comparable; a self-import is reported as module_unknown_import because a unit cannot import itself as a different module.

