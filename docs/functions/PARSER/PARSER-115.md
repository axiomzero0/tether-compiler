# PARSER-115

Interns the '::'-joined text of two ids, preserving full path spellings in one id.

Source: `hot/parser/parser_decls.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Interns the '::'-joined text of two ids, preserving full path spellings in one id.

Paths a::b::c are stored as a single interned spelling because Expr carries one name field.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls.cpp`. On failure it does the following,
without any silent fallback: returns the joined id or a partial id when interning fails (arena exhaustion is reported separately).

**Preconditions.** each identifier fits k_max_ident_bytes so the 530-byte buffer cannot overflow.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one buffer copy plus one interner insertion per join.

**Failure paths.** returns the joined id or a partial id when interning fails (arena exhaustion is reported separately).

**Evidence.** path, use, and visibility tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns the joined id or a partial id when interning fails (arena exhaustion is reported separately). The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns the joined id or a partial id when interning fails (arena exhaustion is reported separately).
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: each identifier fits k_max_ident_bytes so the 530-byte buffer cannot overflow.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: each identifier fits k_max_ident_bytes so the 530-byte buffer cannot overflow.

