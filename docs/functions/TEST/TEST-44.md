# TEST-44

The ? operator unwraps user-declared Result-shaped enums and rejects every other operand.

Source: `tests/unit/sema/typecheck_reserved_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

The ? operator unwraps user-declared Result-shaped enums and rejects every other operand.

TTH-015 reserved operator: Result<T, E> with Ok and Err variants must propagate through panic effects, while a bare u32 operand must fail.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_reserved_test.cpp`. On failure it does the following,
without any silent fallback: the accepting fixture aborts on any diagnostic; the rejecting fixture aborts unless type_mismatch is observed.

**Preconditions.** make_ok returns Result<u32, Fail> and both accepting callers declare the panic effect.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two fixtures and one generic enum each.

**Failure paths.** the accepting fixture aborts on any diagnostic; the rejecting fixture aborts unless type_mismatch is observed.

**Evidence.** the pass line "question_operator" printed by this program's main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the accepting fixture aborts on any diagnostic; the rejecting fixture aborts unless type_mismatch is observed. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the accepting fixture aborts on any diagnostic; the rejecting fixture aborts unless type_mismatch is observed.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: make_ok returns Result<u32, Fail> and both accepting callers declare the panic effect.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: make_ok returns Result<u32, Fail> and both accepting callers declare the panic effect.

