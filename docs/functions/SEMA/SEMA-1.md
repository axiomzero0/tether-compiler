# SEMA-1

Runs both resolution phases over a multi-file program: the CrossFileModel validates headers and orders files by import dependencies before registration.

Source: `cold/sema/typecheck.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Runs both resolution phases over a multi-file program: the CrossFileModel validates headers and orders files by import dependencies before registration.

Cross-file references are only sound after import validation and dependency-ordered registration; one shared name space with per-file visibility gates enforces TTH-002 section 2.3.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck.cpp`. On failure it does the following,
without any silent fallback: returns false when header validation, registration, or body checking emitted any error; no partial model escapes on failure.

**Preconditions.** every module was parsed over one shared interner; the modules outlive the model.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(AST nodes) plus O(files^2) header validation.

**Failure paths.** returns false when header validation, registration, or body checking emitted any error; no partial model escapes on failure.

**Evidence.** tests/unit/sema/multifile_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns false when header validation, registration, or body checking emitted any error; no partial model escapes on failure. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns false when header validation, registration, or body checking emitted any error; no partial model escapes on failure.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: every module was parsed over one shared interner; the modules outlive the model.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: every module was parsed over one shared interner; the modules outlive the model.

