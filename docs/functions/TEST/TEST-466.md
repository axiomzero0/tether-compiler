# TEST-466

Proves every extern is declared exactly once: one `declare i32 @tty_write_char`, zero `.1` renames.

Source: `tests/conformance/conformance_rows4.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Proves every extern is declared exactly once: one `declare i32 @tty_write_char`, zero `.1` renames.

The declare phase (declare_panic_and_externs) and the emit phase (declare_function) each created an llvm::Function for the same extern, so LLVM's module symbol table renamed the second to `tty_write_char.1` and every extern shipped twice. The rename is the evidence: counting plain declares alone would pass with the duplicate present, so the row counts the rename too.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_rows4.cpp`. On failure it does the following,
without any silent fallback: a declare count other than one, or any `.1` rename, aborts through the assert contract.

**Preconditions.** the extern ABI symbol mangles as tty_write_char with no suffix.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline run plus substring counts.

**Failure paths.** a declare count other than one, or any `.1` rename, aborts through the assert contract.

**Evidence.** the declare lines of the emitted module.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a declare count other than one, or any `.1` rename, aborts through the assert contract. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a declare count other than one, or any `.1` rename, aborts through the assert contract.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the extern ABI symbol mangles as tty_write_char with no suffix.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the extern ABI symbol mangles as tty_write_char with no suffix.

