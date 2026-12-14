# TEST-467

Proves a function body may end in an unsafe block whose last statement is a return: the block types as never and satisfies the u32 return type with no dead trailing statement.

Source: `tests/conformance/conformance_rows4.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Proves a function body may end in an unsafe block whose last statement is a return: the block types as never and satisfies the u32 return type with no dead trailing statement.

A block ending in `return x;` typed as unit, so the tail-position `unsafe { return *p; }` failed with a spurious type_mismatch at the block unless a dead `return 1_u32;` followed it — the addr_of row of the third table carried exactly that masking dead code. The never typing plus check_assignable's never acceptance is the contract.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_rows4.cpp`. On failure it does the following,
without any silent fallback: a failed compile or a missing return aborts through the assert contract.

**Preconditions.** expr_return types as never and check_assignable accepts a never source.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline run plus substring counts.

**Failure paths.** a failed compile or a missing return aborts through the assert contract.

**Evidence.** the load and ret sites of the emitted module.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a failed compile or a missing return aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a failed compile or a missing return aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: expr_return types as never and check_assignable accepts a never source.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: expr_return types as never and check_assignable accepts a never source.

