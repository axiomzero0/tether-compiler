# SEMA-106

Checks a function body against its registered signature.

Source: `cold/sema/typecheck.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Checks a function body against its registered signature.

Phase two runs only after every signature is registered, so calls resolve completely.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck.cpp`. On failure it does the following,
without any silent fallback: emits body diagnostics; unsafe functions enter the authority context of their declaration.

**Preconditions.** the FunctionInfo for the declaration was appended in phase one.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(body nodes).

**Failure paths.** emits body diagnostics; unsafe functions enter the authority context of their declaration.

**Evidence.** all body-level unit tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits body diagnostics; unsafe functions enter the authority context of their declaration. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits body diagnostics; unsafe functions enter the authority context of their declaration.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the FunctionInfo for the declaration was appended in phase one.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the FunctionInfo for the declaration was appended in phase one.

