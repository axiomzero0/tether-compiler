# PARSER-1

Seeds the canonical compiler vocabulary so every names.hpp constant resolves to its declared id and user text interns at kFirstUserNameId or above.

Source: `hot/parser/parser_decls.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Seeds the canonical compiler vocabulary so every names.hpp constant resolves to its declared id and user text interns at kFirstUserNameId or above.

Sema compares declaration, lifetime, and attribute ids against names.hpp constants, so the parser's own interner must reproduce the pipeline seeding contract exactly. External linkage because the Parser constructor (parser.cpp) calls it.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls.cpp`. On failure it does the following,
without any silent fallback: intern failures surface through later interner exhaustion reporting; each slot receives exactly one entry because a duplicate spelling returns an earlier id and its slot is refilled with an unreachable placeholder.

**Preconditions.** the interner was reserved with capacity for at least kFirstUserNameId entries before this call.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(kFirstUserNameId * table size) startup scans plus one intern per slot; placeholders use bytes that valid source text can never contain.

**Failure paths.** intern failures surface through later interner exhaustion reporting; each slot receives exactly one entry because a duplicate spelling returns an earlier id and its slot is refilled with an unreachable placeholder.

**Evidence.** parser_test asserts the first user identifier interns at exactly builtin::kFirstUserNameId and that builtin spellings resolve to their names.hpp ids.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** intern failures surface through later interner exhaustion reporting; each slot receives exactly one entry because a duplicate spelling returns an earlier id and its slot is refilled with an unreachable placeholder. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   intern failures surface through later interner exhaustion reporting; each slot receives exactly one entry because a duplicate spelling returns an earlier id and its slot is refilled with an unreachable placeholder.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the interner was reserved with capacity for at least kFirstUserNameId entries before this call.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the interner was reserved with capacity for at least kFirstUserNameId entries before this call.

