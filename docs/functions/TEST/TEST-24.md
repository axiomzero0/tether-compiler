# TEST-24

A generic function whose body calls another generic function specializes transitively: the outer instance's body lowers under its bindings and the inner call mints its own instance in the same module.

Source: `tests/unit/ir/tir_cases_generic.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

A generic function whose body calls another generic function specializes transitively: the outer instance's body lowers under its bindings and the inner call mints its own instance in the same module.

The worklist must drain minted instances deterministically; nested generic calls inside a specialized body must resolve their arguments under the ENCLOSING bindings, not the original's parameter names.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/ir/tir_cases_generic.cpp`. On failure it does the following,
without any silent fallback: a failed assert aborts the binary before the case's pass line prints.

**Preconditions.** sema validated both explicit argument lists; the outer call names u32 so the nested id<u32> instance must exist beside the outer<u32> instance.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline pass over a nested generic call chain.

**Failure paths.** a failed assert aborts the binary before the case's pass line prints.

**Evidence.** the pass line "generic_nested_specialization" printed by this program's main.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a failed assert aborts the binary before the case's pass line prints. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a failed assert aborts the binary before the case's pass line prints.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: sema validated both explicit argument lists; the outer call names u32 so the nested id<u32> instance must exist beside the outer<u32> instance.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: sema validated both explicit argument lists; the outer call names u32 so the nested id<u32> instance must exist beside the outer<u32> instance.

