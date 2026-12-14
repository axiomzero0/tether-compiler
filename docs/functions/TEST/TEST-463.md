# TEST-463

Proves the checked div/rem/shl/shr protocol end to end: the quotient/remainder/shift ops appear, each site materializes its aux flag (divisor-is-zero as icmp eq 0, shift-excess as icmp uge width), and the panic branch fires on them.

Source: `tests/conformance/conformance_rows4.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Proves the checked div/rem/shl/shr protocol end to end: the quotient/remainder/shift ops appear, each site materializes its aux flag (divisor-is-zero as icmp eq 0, shift-excess as icmp uge width), and the panic branch fires on them.

The emitter's div/rem/shl/shr cases computed the arithmetic but never defined the aux value the TIR site branches on, so every `/`, `%`, `<<`, `>>` expression failed with lower_unsupported_construct at the llvm stage while the suites stayed green (no row covered them). The flags are the checked-arithmetic protocol of tir.hpp; a row that only checked exit status would pass with the flags missing again.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_rows4.cpp`. On failure it does the following,
without any silent fallback: a missing operator, a missing icmp eq/uge flag, or a missing tether_panic call aborts through the assert contract.

**Preconditions.** the emitted IR text names the ops and intrinsics directly.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline run plus substring counts.

**Failure paths.** a missing operator, a missing icmp eq/uge flag, or a missing tether_panic call aborts through the assert contract.

**Evidence.** the udiv/urem/shl/lshr, icmp, and tether_panic sites of the emitted module.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing operator, a missing icmp eq/uge flag, or a missing tether_panic call aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing operator, a missing icmp eq/uge flag, or a missing tether_panic call aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the emitted IR text names the ops and intrinsics directly.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the emitted IR text names the ops and intrinsics directly.

