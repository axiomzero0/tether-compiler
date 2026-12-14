# TEST-408

runs every conformance case of all three tables in order and prints one pass line plus the total.

Source: `tests/conformance/conformance_main.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

runs every conformance case of all three tables in order and prints one pass line plus the total.

the evidence contract is the printed pass count in deterministic table order; the second and third tables (conformance_rows2.cpp, conformance_rows3.cpp) extend the suite without leaving the print contract.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a failed assertion inside a case aborts the program before the summary line prints.

**Preconditions.** kCheckCases, kCheckCases2, and kCheckCases3 list every case function of this program exactly once.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one printf per case.

**Failure paths.** a failed assertion inside a case aborts the program before the summary line prints.

**Evidence.** the "passed 32 conformance cases" summary line of this binary.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a failed assertion inside a case aborts the program before the summary line prints. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a failed assertion inside a case aborts the program before the summary line prints.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: kCheckCases, kCheckCases2, and kCheckCases3 list every case function of this program exactly once.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: kCheckCases, kCheckCases2, and kCheckCases3 list every case function of this program exactly once.

