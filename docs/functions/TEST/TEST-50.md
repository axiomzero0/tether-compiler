# TEST-50

Fn pointer types carry a full signature and fn values call through them.

Source: `tests/unit/sema/typecheck_reserved_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Fn pointer types carry a full signature and fn values call through them.

TTH-003 fn types: inc must coerce to fn(u32) -> u32 at the apply call site and the indirect call must typecheck.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_reserved_test.cpp`. On failure it does the following,
without any silent fallback: expect_accept aborts if the coercion or the indirect call fails to check.

**Preconditions.** t_fn assembles the fn-ptr type expression with its parameter list.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** three functions and one fixture.

**Failure paths.** expect_accept aborts if the coercion or the indirect call fails to check.

**Evidence.** the pass line "fn_ptr_type_and_call" printed by this program's main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** expect_accept aborts if the coercion or the indirect call fails to check. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   expect_accept aborts if the coercion or the indirect call fails to check.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: t_fn assembles the fn-ptr type expression with its parameter list.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: t_fn assembles the fn-ptr type expression with its parameter list.

