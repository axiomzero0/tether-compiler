# TEST-217

Generic calls need explicit type arguments, which are then bound through the signature.

Source: `tests/unit/sema/typecheck_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Generic calls need explicit type arguments, which are then bound through the signature.

TTH-015: pick<T> called as pick<u32> must check, and the bare call must fail with type_generic_argument_required.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_test.cpp`. On failure it does the following,
without any silent fallback: the accepting fixture aborts on any diagnostic; the rejecting fixture aborts unless the exact id is observed.

**Preconditions.** e_generic_call attaches the explicit argument list to the call node.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two fixtures, one per verdict.

**Failure paths.** the accepting fixture aborts on any diagnostic; the rejecting fixture aborts unless the exact id is observed.

**Evidence.** the pass line "generic_fn_call" printed by this program's main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the accepting fixture aborts on any diagnostic; the rejecting fixture aborts unless the exact id is observed. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the accepting fixture aborts on any diagnostic; the rejecting fixture aborts unless the exact id is observed.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: e_generic_call attaches the explicit argument list to the call node.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: e_generic_call attaches the explicit argument list to the call node.

