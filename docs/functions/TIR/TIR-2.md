# TIR-2

Lowers a user-declared impl method call as a direct call with the receiver prepended.

Source: `cold/ir/tir_build_value.cpp`. Domain: `TIR`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Lowers a user-declared impl method call as a direct call with the receiver prepended.

Methods share the flat name space with free functions but resolve through their receiver form; the callee table index selects the emitted symbol, so same-named methods on different targets stay distinct at call sites even when their textual symbols collide (the emitter renames deterministically).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/ir/tir_build_value.cpp`. On failure it does the following,
without any silent fallback: no matching method emits lower_unsupported_construct; argument arity mismatch against the declared signature emits type_mismatch.

**Preconditions.** the type checker accepted the receiver form; ref receivers pass the reference value because 0.1 references are values; bodies that name the receiver bind the parameter by the interned self id.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(functions) lookup plus one call instruction.

**Failure paths.** no matching method emits lower_unsupported_construct; argument arity mismatch against the declared signature emits type_mismatch.

**Evidence.** tests/unit/ir/tir_test.cpp impl-method cases.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** no matching method emits lower_unsupported_construct; argument arity mismatch against the declared signature emits type_mismatch. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   no matching method emits lower_unsupported_construct; argument arity mismatch against the declared signature emits type_mismatch.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the type checker accepted the receiver form; ref receivers pass the reference value because 0.1 references are values; bodies that name the receiver bind the parameter by the interned self id.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the type checker accepted the receiver form; ref receivers pass the reference value because 0.1 references are values; bodies that name the receiver bind the parameter by the interned self id.

