# SEMA-401

Builds the model: collects headers and imports, rejects duplicate module paths, unknown, duplicate, and self imports, and orders files by import dependencies.

Source: `cold/sema/multifile.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Builds the model: collects headers and imports, rejects duplicate module paths, unknown, duplicate, and self imports, and orders files by import dependencies.

One deterministic validation pass keeps every cross-file rule testable and gives the type checker a single trusted model.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/multifile.cpp`. On failure it does the following,
without any silent fallback: returns a model whose check_order still lists every file; cycle leftovers append in ascending file id so later stages remain deterministic.

**Preconditions.** modules arrive in input order; the interner is shared across their parsers.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(files^2) for validation, resolution, and the selection-based topological sort.

**Failure paths.** returns a model whose check_order still lists every file; cycle leftovers append in ascending file id so later stages remain deterministic.

**Evidence.** multifile_test asserts each rejection and the exact order.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns a model whose check_order still lists every file; cycle leftovers append in ascending file id so later stages remain deterministic. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns a model whose check_order still lists every file; cycle leftovers append in ascending file id so later stages remain deterministic.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: modules arrive in input order; the interner is shared across their parsers.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: modules arrive in input order; the interner is shared across their parsers.

