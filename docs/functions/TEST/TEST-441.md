# TEST-441

Assert-based TIR unit cases for the construction family: the payload-less variant value materializes as a discriminant constant of the enum's nominal type, a plain loop with break carries a terminated header plus a merge that break edges (not an unreachable trap) enter, and a struct literal lowers to one alloca plus one offset store per field.

Source: `tests/unit/ir/tir_cases_enum.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Assert-based TIR unit cases for the construction family: the payload-less variant value materializes as a discriminant constant of the enum's nominal type, a plain loop with break carries a terminated header plus a merge that break edges (not an unreachable trap) enter, and a struct literal lowers to one alloca plus one offset store per field.

Variant construction and the plain-loop header are the two source constructs whose mis-lowering silently produces invalid modules (a missing header terminator fails LLVM verification; a missing variant constant emits a name error after sema already accepted the qualified name), so both shapes are pinned by named cases before emission sees them.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/ir/tir_cases_enum.cpp`. On failure it does the following,
without any silent fallback: a failed assertion aborts the binary through the standard assert path (-UNDEBUG); no silent substitutions exist.

**Preconditions.** cases compile small in-memory sources through the real Parser, TypeChecker, BorrowChecker, and TirBuilder wired exactly like the driver (the parser-owned interner resolves names for the checker and the builder); the checked and borrow stages accept every case source before lowering runs.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** milliseconds per case; each case owns a fresh arena, sink, parser, and builder.

**Failure paths.** a failed assertion aborts the binary through the standard assert path (-UNDEBUG); no silent substitutions exist.

**Evidence.** the enum/loop-case lines of the case table in tir_test.cpp; main() prints one pass line per case.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a failed assertion aborts the binary through the standard assert path (-UNDEBUG); no silent substitutions exist. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a failed assertion aborts the binary through the standard assert path (-UNDEBUG); no silent substitutions exist.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: cases compile small in-memory sources through the real Parser, TypeChecker, BorrowChecker, and TirBuilder wired exactly like the driver (the parser-owned interner resolves names for the checker and the builder); the checked and borrow stages accept every case source before lowering runs.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: cases compile small in-memory sources through the real Parser, TypeChecker, BorrowChecker, and TirBuilder wired exactly like the driver (the parser-owned interner resolves names for the checker and the builder); the checked and borrow stages accept every case source before lowering runs.

