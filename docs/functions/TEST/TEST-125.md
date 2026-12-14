# TEST-125

Runs the full generation path: front end, engine construction with the interner resolver, and generate().

Source: `tests/unit/verify/verify_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Runs the full generation path: front end, engine construction with the interner resolver, and generate().

generation cases must observe the manifest exactly as the driver produces it between checking and lowering.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/verify/verify_test.cpp`. On failure it does the following,
without any silent fallback: a failed front-end assert aborts before generation; the manifest is returned regardless of sink state.

**Preconditions.** the session outlives the call so the parser interner backs every display name.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one front-end pass plus one bounded walk per contracted function.

**Failure paths.** a failed front-end assert aborts before generation; the manifest is returned regardless of sink state.

**Evidence.** used by the generation cases of this program.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a failed front-end assert aborts before generation; the manifest is returned regardless of sink state. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a failed front-end assert aborts before generation; the manifest is returned regardless of sink state.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the session outlives the call so the parser interner backs every display name.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the session outlives the call so the parser interner backs every display name.

