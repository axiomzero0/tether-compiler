# TEST-439

A payload-less qualified variant value (Color::Green) lowers to a const_int of the declared discriminant typed as the enum's nominal, and a match over it compares against that constant.

Source: `tests/unit/ir/tir_cases_enum.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

A payload-less qualified variant value (Color::Green) lowers to a const_int of the declared discriminant typed as the enum's nominal, and a match over it compares against that constant.

Construction is the other half of the enum decision surface (TTH-003 section 8.3): sema resolves the joined name to the enum type, so lowering must materialize the same discriminant constant the match chain compares against, or the two ends of the protocol disagree.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/ir/tir_cases_enum.cpp`. On failure it does the following,
without any silent fallback: a failed assert aborts the binary before the case's pass line prints.

**Preconditions.** the pattern parser keeps the last segment for arms; explicit discriminants count from zero.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline pass over one construction and match.

**Failure paths.** a failed assert aborts the binary before the case's pass line prints.

**Evidence.** the pass line "enum_variant_construct_const" printed by this program's main.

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
   produces it; the source's own assumption record is: the pattern parser keeps the last segment for arms; explicit discriminants count from zero.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the pattern parser keeps the last segment for arms; explicit discriminants count from zero.

