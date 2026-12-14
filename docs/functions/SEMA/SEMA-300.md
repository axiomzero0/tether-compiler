# SEMA-300

Types the copy, borrow, pointer, and layout intrinsics by name id with fixed arity.

Source: `cold/sema/typecheck_call.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Types the copy, borrow, pointer, and layout intrinsics by name id with fixed arity.

Intrinsic contracts are closed in 0.1; each form has one deterministic signature.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_call.cpp`. On failure it does the following,
without any silent fallback: emits type_mismatch for arity and operand-shape violations; unsafe forms call check_unsafe_operation.

**Preconditions.** the callee name id is one of the intrinsic vocabulary ids.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(args) plus one pool scan for produced references.

**Failure paths.** emits type_mismatch for arity and operand-shape violations; unsafe forms call check_unsafe_operation.

**Evidence.** intrinsic typing tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits type_mismatch for arity and operand-shape violations; unsafe forms call check_unsafe_operation. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits type_mismatch for arity and operand-shape violations; unsafe forms call check_unsafe_operation.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the callee name id is one of the intrinsic vocabulary ids.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the callee name id is one of the intrinsic vocabulary ids.

