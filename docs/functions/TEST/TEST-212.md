# TEST-212

A let with a struct pattern binds every field with its declared type.

Source: `tests/unit/sema/typecheck_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

A let with a struct pattern binds every field with its declared type.

TTH-003 pattern binding: Point { x, y } must introduce x and y as u32 so returning x typechecks.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_test.cpp`. On failure it does the following,
without any silent fallback: expect_accept aborts if a binding is missing or typed differently from the field.

**Preconditions.** p_struct assembles the field-name and subpattern arrays the checker walks.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one struct, one pattern, one struct literal.

**Failure paths.** expect_accept aborts if a binding is missing or typed differently from the field.

**Evidence.** the pass line "let_pattern_binds_fields" printed by this program's main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** expect_accept aborts if a binding is missing or typed differently from the field. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   expect_accept aborts if a binding is missing or typed differently from the field.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: p_struct assembles the field-name and subpattern arrays the checker walks.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: p_struct assembles the field-name and subpattern arrays the checker walks.

