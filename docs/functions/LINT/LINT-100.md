# LINT-100

Matches a shell-style glob with slash segments against a path.

Source: `tools/cep_lint/src/scan.cpp`. Domain: `LINT`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Matches a shell-style glob with slash segments against a path.

file_globs use ** for recursive spans and * within one segment (50.1).

**Inputs and outputs.** The contract comes from the source comment block of
`tools/cep_lint/src/scan.cpp`. On failure it does the following,
without any silent fallback: none; a malformed pattern matches nothing.

**Preconditions.** forward slashes.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** Exponential only in consecutive wildcards; patterns are configuration data.

**Failure paths.** none; a malformed pattern matches nothing.

**Evidence.** glob scenarios.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** none; a malformed pattern matches nothing. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   none; a malformed pattern matches nothing.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: forward slashes.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: forward slashes.

