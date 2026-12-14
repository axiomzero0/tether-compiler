# TEST-42

checked_, wrapping_, saturating_, and overflowing_ arithmetic methods typecheck against the operand type.

Source: `tests/unit/sema/typecheck_reserved_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

checked_, wrapping_, saturating_, and overflowing_ arithmetic methods typecheck against the operand type.

TTH-007 reserved arithmetic vocabulary: all four prefixes must resolve as u32 methods returning u32.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_reserved_test.cpp`. On failure it does the following,
without any silent fallback: expect_accept aborts if any method id fails to resolve or the result type differs from u32.

**Preconditions.** builtin::arith_method_id composes the interned method names the front end would produce.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one fixture and four method calls.

**Failure paths.** expect_accept aborts if any method id fails to resolve or the result type differs from u32.

**Evidence.** the pass line "checked_wrapping_arith_accept" printed by this program's main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** expect_accept aborts if any method id fails to resolve or the result type differs from u32. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   expect_accept aborts if any method id fails to resolve or the result type differs from u32.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: builtin::arith_method_id composes the interned method names the front end would produce.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: builtin::arith_method_id composes the interned method names the front end would produce.

