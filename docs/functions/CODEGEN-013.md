# CODEGEN-013

Converts flagged result cells and their per-edge stores into phi nodes at merge blocks.

Source: `cold/codegen/llvm_emit_module.cpp`.

## Tier 1: Beginner

Converts flagged result cells and their per-edge stores into phi nodes at merge blocks.

The TIR join protocol (k_flag_result_cell plus one k_flag_result_store per incoming edge plus a single load) lowers into one phi per cell; user mut bindings are never flagged and always keep their alloca form, so no shape heuristic runs over the emitted IR.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/codegen/llvm_emit_module.cpp`. On failure it does the following,
without any silent fallback: leaves the cell as alloca/store/load when an edge store is missing or a cell carries more than one load, keeping IR valid rather than fabricating a phi.

**Preconditions.** cell allocas, stores, and loads were recorded during instruction emission; recorded pointers stay live until this pass runs.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(cells x (edges + stores)).

**Failure paths.** leaves the cell as alloca/store/load when an edge store is missing or a cell carries more than one load, keeping IR valid rather than fabricating a phi.

**Evidence.** if/else phi case of tests/unit/codegen/codegen_test.cpp; mut-binding cells of the driver smoke programs keep their alloca/store/load shape.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** leaves the cell as alloca/store/load when an edge store is missing or a cell carries more than one load, keeping IR valid rather than fabricating a phi. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   cell allocas, stores, and loads were recorded during instruction emission; recorded pointers stay live until this pass runs.

