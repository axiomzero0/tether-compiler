# TEST-135

proves dependency-ordered registration: the first listed file may use a pub struct of a later file when it imports the module, and the same reference without the import reports name_not_imported.

Source: `tests/unit/sema/multifile_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves dependency-ordered registration: the first listed file may use a pub struct of a later file when it imports the module, and the same reference without the import reports name_not_imported.

signatures canonicalize during registration, so the checker must register imported modules first; without that order the row would report type_unknown.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/multifile_test.cpp`. On failure it does the following,
without any silent fallback: the ordered row failing, or the unimported row lacking name_visibility, aborts via assert.

**Preconditions.** the struct type is referenced in a signature so canonicalization happens at registration time.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** four parses and two program checks.

**Failure paths.** the ordered row failing, or the unimported row lacking name_visibility, aborts via assert.

**Evidence.** the assertions below; listed in kProgramCases and run by main().

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** the ordered row failing, or the unimported row lacking name_visibility, aborts via assert. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   the ordered row failing, or the unimported row lacking name_visibility, aborts via assert.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the struct type is referenced in a signature so canonicalization happens at registration time.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the struct type is referenced in a signature so canonicalization happens at registration time.

