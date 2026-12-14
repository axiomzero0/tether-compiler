# LINT-103

Expands command-line targets: explicit files always scan, directories expand through the configured globs in sorted order.

Source: `tools/cep_lint/src/scan.cpp`. Domain: `LINT`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Expands command-line targets: explicit files always scan, directories expand through the configured globs in sorted order.

50.1 fixes target semantics and determinism requires sorted traversal.

**Inputs and outputs.** The contract comes from the source comment block of
`tools/cep_lint/src/scan.cpp`. On failure it does the following,
without any silent fallback: an unreadable explicit target fails with bootstrap 1; unknown explicit targets fail with bootstrap 1.

**Preconditions.** POSIX filesystem.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(tree size).

**Failure paths.** an unreadable explicit target fails with bootstrap 1; unknown explicit targets fail with bootstrap 1.

**Evidence.** target scenarios of the self-test.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** an unreadable explicit target fails with bootstrap 1; unknown explicit targets fail with bootstrap 1. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   an unreadable explicit target fails with bootstrap 1; unknown explicit targets fail with bootstrap 1.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: POSIX filesystem.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: POSIX filesystem.

