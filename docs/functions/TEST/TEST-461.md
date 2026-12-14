# TEST-461

A struct literal lowers to one alloca plus one offset store per field, and the bound cell serves later field loads at their laid-out offsets.

Source: `tests/unit/ir/tir_cases_enum.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

A struct literal lowers to one alloca plus one offset store per field, and the bound cell serves later field loads at their laid-out offsets.

Construction is the aggregate counterpart of field access (TTH-003 aggregates): the layout table's offsets are the single source of placement truth, and the case pins that a two-field literal stores both fields and a subsequent read loads through the same cell.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/ir/tir_cases_enum.cpp`. On failure it does the following,
without any silent fallback: a failed assert aborts the binary before the case's pass line prints.

**Preconditions.** the parser carries the struct id on the literal and field names on the initializer values; the struct is #[copy] so the borrow pass accepts the local.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline pass over one construction and read.

**Failure paths.** a failed assert aborts the binary before the case's pass line prints.

**Evidence.** the pass line "struct_literal_stores_fields" printed by this program's main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a failed assert aborts the binary before the case's pass line prints. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a failed assert aborts the binary before the case's pass line prints.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the parser carries the struct id on the literal and field names on the initializer values; the struct is #[copy] so the borrow pass accepts the local.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the parser carries the struct id on the literal and field names on the initializer values; the struct is #[copy] so the borrow pass accepts the local.

