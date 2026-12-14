# LINT-120

Entry point that parses one complete JSON document.

Source: `tools/cep_lint/src/json.cpp`. Domain: `LINT`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Entry point that parses one complete JSON document.

All JSON files flow through one parser so failure reporting and ordering behave identically everywhere.

**Inputs and outputs.** The contract comes from the source comment block of
`tools/cep_lint/src/json.cpp`. On failure it does the following,
without any silent fallback: Returns false and fills the error with the source label and position on any defect, including trailing content.

**Preconditions.** The document is a single JSON value.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** Single pass over the input.

**Failure paths.** Returns false and fills the error with the source label and position on any defect, including trailing content.

**Evidence.** the self-test materializes and loads every scenario config through this entry point.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** Returns false and fills the error with the source label and position on any defect, including trailing content. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   Returns false and fills the error with the source label and position on any defect, including trailing content.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: The document is a single JSON value.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: The document is a single JSON value.

