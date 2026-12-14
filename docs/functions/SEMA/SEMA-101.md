# SEMA-101

Validates a struct declaration: names, generics, fields, self-reference, and copy attribute.

Source: `cold/sema/typecheck_decl.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Validates a struct declaration: names, generics, fields, self-reference, and copy attribute.

Nominal identity, layout recursion, and self-referential storage are rejected here (TTH-004-OQ-003).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_decl.cpp`. On failure it does the following,
without any silent fallback: emits parse_reserved_construct, name_duplicate, shadowing, type_missing_lifetime, type_unsized_local, self_referential_struct, type_recursive_indirection.

**Preconditions.** called once per struct in phase one.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(fields^2) for duplicate detection plus O(fields) canonicalization.

**Failure paths.** emits parse_reserved_construct, name_duplicate, shadowing, type_missing_lifetime, type_unsized_local, self_referential_struct, type_recursive_indirection.

**Evidence.** nominal typing and recursion tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** emits parse_reserved_construct, name_duplicate, shadowing, type_missing_lifetime, type_unsized_local, self_referential_struct, type_recursive_indirection. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   emits parse_reserved_construct, name_duplicate, shadowing, type_missing_lifetime, type_unsized_local, self_referential_struct, type_recursive_indirection.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: called once per struct in phase one.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: called once per struct in phase one.

