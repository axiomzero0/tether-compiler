# BORROW-107

builds a struct literal from name/expression initializer pairs.

Source: `tests/unit/sema/borrow_test.cpp`. Domain: `BORROW`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

builds a struct literal from name/expression initializer pairs.

constructing the non-Copy struct is what creates the obligations the cases enforce.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/borrow_test.cpp`. On failure it does the following,
without any silent fallback: none; the builder only fills node fields and runs no assertion.

**Preconditions.** the struct id and field ids refer to a struct declared in the same module.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one bump per node and field pair plus the pointer array.

**Failure paths.** none; the builder only fills node fields and runs no assertion.

**Evidence.** the Buffer fixtures of the ownership cases.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** none; the builder only fills node fields and runs no assertion. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   none; the builder only fills node fields and runs no assertion.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the struct id and field ids refer to a struct declared in the same module.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the struct id and field ids refer to a struct declared in the same module.

