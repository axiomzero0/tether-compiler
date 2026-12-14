# LINT-102

Segments one source into line records, comment blocks, the file header, function definitions, and declared CEP:ID values.

Source: `tools/cep_lint/src/scan.cpp`. Domain: `LINT`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Segments one source into line records, comment blocks, the file header, function definitions, and declared CEP:ID values.

Every check consumes these views; segmentation happens once so rule code stays pure (50.2).

**Inputs and outputs.** The contract comes from the source comment block of
`tools/cep_lint/src/scan.cpp`. On failure it does the following,
without any silent fallback: unterminated comments or strings degrade to end-of-file; extraction never throws.

**Preconditions.** C++ line and block comments, double and single quoted literals with escapes, preprocessor lines start with optional blanks then '#'.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(bytes) plus O(functions x body lines).

**Failure paths.** unterminated comments or strings degrade to end-of-file; extraction never throws.

**Evidence.** the self-test manifest segmentation scenarios.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** unterminated comments or strings degrade to end-of-file; extraction never throws. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   unterminated comments or strings degrade to end-of-file; extraction never throws.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: C++ line and block comments, double and single quoted literals with escapes, preprocessor lines start with optional blanks then '#'.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: C++ line and block comments, double and single quoted literals with escapes, preprocessor lines start with optional blanks then '#'.

