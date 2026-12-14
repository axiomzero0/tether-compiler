# SEMA-120

Maps a builtin primitive type name id to its TypeKind.

Source: `include/tether/sema/names.hpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Maps a builtin primitive type name id to its TypeKind.

typing and borrow checking must agree on one id-to-kind map for builtin names.

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/sema/names.hpp`. On failure it does the following,
without any silent fallback: returns TypeKind::error for ids outside the primitive range; callers reject them.

**Preconditions.** the id names a compiler-reserved spelling seeded into the interner by the driver.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) switch dispatch.

**Failure paths.** returns TypeKind::error for ids outside the primitive range; callers reject them.

**Evidence.** the builtin-type cases of tests/unit/sema/typecheck_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns TypeKind::error for ids outside the primitive range; callers reject them. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns TypeKind::error for ids outside the primitive range; callers reject them.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the id names a compiler-reserved spelling seeded into the interner by the driver.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the id names a compiler-reserved spelling seeded into the interner by the driver.

