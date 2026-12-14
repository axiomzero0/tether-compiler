# SEMA-114

Typechecks the payload expressions of one function's contract clauses (TTH-006 section 4.3).

Source: `cold/sema/typecheck.cpp`. Domain: `SEMA`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Typechecks the payload expressions of one function's contract clauses (TTH-006 section 4.3).

Contracts must carry one defined meaning whether or not proof is enabled: the shared expression checker gives requires, ensures, and decreases payloads the single reading the verification engine later encodes.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck.cpp`. On failure it does the following,
without any silent fallback: a payload that fails expression checking inherits those diagnostics; a payload whose type is not bool emits verify_contract_not_bool.

**Preconditions.** parameter bindings are already registered in the current scope; the return type is canonical; an ensures payload binds the seeded result name only when no parameter shadows it.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(payload expressions).

**Failure paths.** a payload that fails expression checking inherits those diagnostics; a payload whose type is not bool emits verify_contract_not_bool.

**Evidence.** the contract payload cases of the sema and verification unit tests.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a payload that fails expression checking inherits those diagnostics; a payload whose type is not bool emits verify_contract_not_bool. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a payload that fails expression checking inherits those diagnostics; a payload whose type is not bool emits verify_contract_not_bool.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: parameter bindings are already registered in the current scope; the return type is canonical; an ensures payload binds the seeded result name only when no parameter shadows it.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: parameter bindings are already registered in the current scope; the return type is canonical; an ensures payload binds the seeded result name only when no parameter shadows it.

