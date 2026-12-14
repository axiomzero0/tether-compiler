# TEST-421

proves the cross-file visibility gate through the real driver: a call into an imported module without the import line reports name_not_imported and exits with the diagnostics code.

Source: `tests/conformance/conformance_main.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves the cross-file visibility gate through the real driver: a call into an imported module without the import line reports name_not_imported and exits with the diagnostics code.

imports are the only cross-module visibility channel (TTH-002 section 2.3); the driver must turn the sema gate into the documented exit code.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: the missing-import program compiling cleanly aborts through the assert contract.

**Preconditions.** the caller-supplied sink receives every diagnostic of the program.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two file writes plus one pipeline run that stops at typecheck.

**Failure paths.** the missing-import program compiling cleanly aborts through the assert contract.

**Evidence.** the name_not_imported record of the sink.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the missing-import program compiling cleanly aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the missing-import program compiling cleanly aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the caller-supplied sink receives every diagnostic of the program.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the caller-supplied sink receives every diagnostic of the program.

