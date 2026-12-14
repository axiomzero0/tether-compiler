# CODEGEN-013

Converts flagged result cells and their per-edge stores into phi nodes at merge blocks.

Source: `cold/codegen/llvm_emit_module.cpp`. Domain: `CODEGEN`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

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

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** leaves the cell as alloca/store/load when an edge store is missing or a cell carries more than one load, keeping IR valid rather than fabricating a phi. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   leaves the cell as alloca/store/load when an edge store is missing or a cell carries more than one load, keeping IR valid rather than fabricating a phi.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: cell allocas, stores, and loads were recorded during instruction emission; recorded pointers stay live until this pass runs.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: cell allocas, stores, and loads were recorded during instruction emission; recorded pointers stay live until this pass runs.

