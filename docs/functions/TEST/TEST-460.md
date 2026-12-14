# TEST-460

Third conformance case table: aggregate construction, the honest gates, the payload-enum call row, and addr_of on direct bindings.

Source: `tests/conformance/conformance_rows3.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Third conformance case table: aggregate construction, the honest gates, the payload-enum call row, and addr_of on direct bindings.

conformance_rows2.cpp approached its atomic-file line budget; the third table keeps the same print contract with main() running all three tables in order.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_rows3.cpp`. On failure it does the following,
without any silent fallback: a failed assertion inside a row aborts the program before the summary line prints.

**Preconditions.** kCheckCases3 lists every row function of this file exactly once.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one entry per row.

**Failure paths.** a failed assertion inside a row aborts the program before the summary line prints.

**Evidence.** the "passed N conformance cases" summary line counts all three tables.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a failed assertion inside a row aborts the program before the summary line prints. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a failed assertion inside a row aborts the program before the summary line prints.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: kCheckCases3 lists every row function of this file exactly once.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: kCheckCases3 lists every row function of this file exactly once.

