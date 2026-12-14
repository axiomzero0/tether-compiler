# PARSER-109

Parses one full function declaration: name, generics, parameters, return type, effects clause or #[effects(...)] attribute, contracts, and body or prototype.

Source: `hot/parser/parser_decls_fns.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses one full function declaration: name, generics, parameters, return type, effects clause or #[effects(...)] attribute, contracts, and body or prototype.

TTH-002 section 13.4 makes the effects clause mandatory (PAR-003) and the attribute form an accepted normalization into FnDecl::effects_mask.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_fns.cpp`. On failure it does the following,
without any silent fallback: a missing arrow emits parse_missing_return_type, a missing effects clause emits parse_missing_effects, a missing body brace emits parse_missing_fn_body; each failure leaves an explicitly null or error slot.

**Preconditions.** the fn keyword is current; unsafe/const/extern flags and the ABI id arrive from the caller; attribute-supplied effects merge into the mask.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(signature + body) with one node per param, generic, and contract.

**Failure paths.** a missing arrow emits parse_missing_return_type, a missing effects clause emits parse_missing_effects, a missing body brace emits parse_missing_fn_body; each failure leaves an explicitly null or error slot.

**Evidence.** PAR-002, PAR-003, full-signature, extern, and #[effects(...)] cases in the parser tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing arrow emits parse_missing_return_type, a missing effects clause emits parse_missing_effects, a missing body brace emits parse_missing_fn_body; each failure leaves an explicitly null or error slot. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing arrow emits parse_missing_return_type, a missing effects clause emits parse_missing_effects, a missing body brace emits parse_missing_fn_body; each failure leaves an explicitly null or error slot.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the fn keyword is current; unsafe/const/extern flags and the ABI id arrive from the caller; attribute-supplied effects merge into the mask.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the fn keyword is current; unsafe/const/extern flags and the ABI id arrive from the caller; attribute-supplied effects merge into the mask.

