# TEST-40

copy() requires a trivially copyable or deriving type; a plain struct is rejected and a u32 passes.

Source: `tests/unit/sema/typecheck_reserved_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

copy() requires a trivially copyable or deriving type; a plain struct is rejected and a u32 passes.

TTH-007 copy semantics: Buffer without the Copy attribute must fail while the primitive checks.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_reserved_test.cpp`. On failure it does the following,
without any silent fallback: the rejecting fixture aborts unless type_mismatch is observed; the accepting fixture aborts on any diagnostic.

**Preconditions.** d_struct attaches the kAttrCopy attribute only when asked, so Buffer is non-copy by construction.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two fixtures, one per verdict.

**Failure paths.** the rejecting fixture aborts unless type_mismatch is observed; the accepting fixture aborts on any diagnostic.

**Evidence.** the pass line "copy_non_copy_reject" printed by this program's main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the rejecting fixture aborts unless type_mismatch is observed; the accepting fixture aborts on any diagnostic. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the rejecting fixture aborts unless type_mismatch is observed; the accepting fixture aborts on any diagnostic.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: d_struct attaches the kAttrCopy attribute only when asked, so Buffer is non-copy by construction.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: d_struct attaches the kAttrCopy attribute only when asked, so Buffer is non-copy by construction.

