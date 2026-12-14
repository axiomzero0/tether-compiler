# LINT-114

Loads the self-test manifest and runs every scenario against the live configuration.

Source: `tools/cep_lint/src/main.cpp`. Domain: `LINT`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Loads the self-test manifest and runs every scenario against the live configuration.

50.6 item 3 requires exact-count scenarios for every rule.

**Inputs and outputs.** The contract comes from the source comment block of
`tools/cep_lint/src/main.cpp`. On failure it does the following,
without any silent fallback: returns false when any scenario fails; a missing manifest is a bootstrap 1 failure.

**Preconditions.** the manifest lives at tools/cep_lint/tests/manifest.json relative to the working directory or the repository root.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** One scan per scenario.

**Failure paths.** returns false when any scenario fails; a missing manifest is a bootstrap 1 failure.

**Evidence.** the self-test gate.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns false when any scenario fails; a missing manifest is a bootstrap 1 failure. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns false when any scenario fails; a missing manifest is a bootstrap 1 failure.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the manifest lives at tools/cep_lint/tests/manifest.json relative to the working directory or the repository root.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the manifest lives at tools/cep_lint/tests/manifest.json relative to the working directory or the repository root.

