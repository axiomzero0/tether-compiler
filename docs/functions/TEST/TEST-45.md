# TEST-45

Calling an io-effect callee from an effects-free caller is rejected, and declaring io on the caller accepts it.

Source: `tests/unit/sema/typecheck_reserved_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Calling an io-effect callee from an effects-free caller is rejected, and declaring io on the caller accepts it.

TTH-016 effect discipline: the callee mask must be a subset of the caller mask or effect_missing fires.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_reserved_test.cpp`. On failure it does the following,
without any silent fallback: the rejecting fixture aborts unless effect_missing is observed; the accepting fixture aborts on any diagnostic.

**Preconditions.** sema::effect_bit builds the io mask exactly as the parser would.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two fixtures, one per verdict.

**Failure paths.** the rejecting fixture aborts unless effect_missing is observed; the accepting fixture aborts on any diagnostic.

**Evidence.** the pass line "effect_missing_reject" printed by this program's main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the rejecting fixture aborts unless effect_missing is observed; the accepting fixture aborts on any diagnostic. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the rejecting fixture aborts unless effect_missing is observed; the accepting fixture aborts on any diagnostic.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: sema::effect_bit builds the io mask exactly as the parser would.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: sema::effect_bit builds the io mask exactly as the parser would.

