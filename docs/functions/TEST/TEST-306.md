# TEST-306

proves exit codes: a valid source succeeds and a let without annotation exits with diagnostics while the sink retains the record.

Source: `tests/unit/codegen/codegen_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves exit codes: a valid source succeeds and a let without annotation exits with diagnostics while the sink retains the record.

the driver contract maps pipeline failure to ExitCode::diagnostics with the diagnostic routed to the supplied sink (TTH-002 section 15.3).

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/codegen/codegen_test.cpp`. On failure it does the following,
without any silent fallback: the case fails on wrong exit codes, a silent sink, or a missing type-annotation diagnostic.

**Preconditions.** parse_missing_type_annotation is the rule for an unannotated let.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two pipeline runs.

**Failure paths.** the case fails on wrong exit codes, a silent sink, or a missing type-annotation diagnostic.

**Evidence.** driver exit-code table of include/tether/driver/driver.hpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the case fails on wrong exit codes, a silent sink, or a missing type-annotation diagnostic. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the case fails on wrong exit codes, a silent sink, or a missing type-annotation diagnostic.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: parse_missing_type_annotation is the rule for an unannotated let.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: parse_missing_type_annotation is the rule for an unannotated let.

