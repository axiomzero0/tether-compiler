# PARSER-102

Parses the `#[name]` / `#[name(args)]` attribute list, maps names to canonical ids, lowers #[derive(Copy)] to the bare kAttrCopy form, and rejects the `@` dialect and unknown names.

Source: `hot/parser/parser_decls_items.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses the `#[name]` / `#[name(args)]` attribute list, maps names to canonical ids, lowers #[derive(Copy)] to the bare kAttrCopy form, and rejects the `@` dialect and unknown names.

Dialect canonicalization C-01 and TTH-002-OQ-007 make the hash form the only attribute syntax and the registry closed at parse time.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_items.cpp`. On failure it does the following,
without any silent fallback: an `@` form, unknown name, or malformed bracket emits parse_invalid_attribute and the offending attribute is skipped; well-formed attributes are still collected.

**Preconditions.** attribute arguments are skipped by bracket/brace/paren depth and preserved as interned raw source slices.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(attribute tokens) with one interner insertion per argument slice.

**Failure paths.** an `@` form, unknown name, or malformed bracket emits parse_invalid_attribute and the offending attribute is skipped; well-formed attributes are still collected.

**Evidence.** PAR-008, @-rejection, repr/derive/non_exhaustive/effects/contract-attribute cases in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** an `@` form, unknown name, or malformed bracket emits parse_invalid_attribute and the offending attribute is skipped; well-formed attributes are still collected. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   an `@` form, unknown name, or malformed bracket emits parse_invalid_attribute and the offending attribute is skipped; well-formed attributes are still collected.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: attribute arguments are skipped by bracket/brace/paren depth and preserved as interned raw source slices.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: attribute arguments are skipped by bracket/brace/paren depth and preserved as interned raw source slices.

