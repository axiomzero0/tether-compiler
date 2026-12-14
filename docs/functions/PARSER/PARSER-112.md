# PARSER-112

Parses the parameter list of a function declaration, including bare, shared, and mutable self receivers.

Source: `hot/parser/parser_decls_fns.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses the parameter list of a function declaration, including bare, shared, and mutable self receivers.

TTH-002 section 13.4 fixes `identifier : type` parameters; receiver encodings ride Param::self_kind for sema.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_fns.cpp`. On failure it does the following,
without any silent fallback: a missing name or annotation emits parse_expected_token or parse_missing_type_annotation with a type_error slot; the list recovers at commas.

**Preconditions.** the opening parenthesis is current and consumed here.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(parameters).

**Failure paths.** a missing name or annotation emits parse_expected_token or parse_missing_type_annotation with a type_error slot; the list recovers at commas.

**Evidence.** parameter-list and self-receiver cases in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing name or annotation emits parse_expected_token or parse_missing_type_annotation with a type_error slot; the list recovers at commas. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing name or annotation emits parse_expected_token or parse_missing_type_annotation with a type_error slot; the list recovers at commas.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the opening parenthesis is current and consumed here.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the opening parenthesis is current and consumed here.

