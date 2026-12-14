# SEMA-315

Resolves a qualified enum-variant value name (Enum::Variant, interned by the parser as one joined id) to the enum's type.

Source: `cold/sema/typecheck_call.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Resolves a qualified enum-variant value name (Enum::Variant, interned by the parser as one joined id) to the enum's type.

Variant construction from source is the enum decision surface (TTH-003 section 8.3): the expression parser joins the segments around the :: separator into one id, so the value resolver must split that text back into enum and variant names and match them against the registered declarations; payload-bearing variants have no 0.1 construction form, so only the payload-less spelling resolves.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_call.cpp`. On failure it does the following,
without any silent fallback: returns null when the name text carries no :: separator, matches no enum, matches no variant of a matching enum, or names a payload-bearing variant; the caller then emits name_undefined.

**Preconditions.** the name-text hook resolves ids through the parser-owned interner; enum registration completed in phase one; the joined id's left segment is the enum name and the right segment the variant.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(enums x variants) per qualified name plus one resolver call.

**Failure paths.** returns null when the name text carries no :: separator, matches no enum, matches no variant of a matching enum, or names a payload-bearing variant; the caller then emits name_undefined.

**Evidence.** the enum-variant construction conformance row and the TIR construction unit case.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns null when the name text carries no :: separator, matches no enum, matches no variant of a matching enum, or names a payload-bearing variant; the caller then emits name_undefined. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns null when the name text carries no :: separator, matches no enum, matches no variant of a matching enum, or names a payload-bearing variant; the caller then emits name_undefined.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the name-text hook resolves ids through the parser-owned interner; enum registration completed in phase one; the joined id's left segment is the enum name and the right segment the variant.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the name-text hook resolves ids through the parser-owned interner; enum registration completed in phase one; the joined id's left segment is the enum name and the right segment the variant.

