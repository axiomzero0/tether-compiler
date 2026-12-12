# TEST-2

Assert-based TIR unit cases: checked arithmetic panic sites, wrapping arithmetic, literal typing, mutable cells, the result-cell join protocol, match decision chains, parameter binding, deterministic rebuilds, and block termination.

Source: `tests/unit/ir/tir_cases.cpp`.

## Tier 1: Beginner

Assert-based TIR unit cases: checked arithmetic panic sites, wrapping arithmetic, literal typing, mutable cells, the result-cell join protocol, match decision chains, parameter binding, deterministic rebuilds, and block termination.

The TIR is the frontend contract consumed by LLVM emission; every opcode, operand, flag, and block-shape rule of the lowering must be pinned by a named case so emission and the IR record stay in lockstep.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/ir/tir_cases.cpp`. On failure it does the following,
without any silent fallback: a failed assertion aborts the binary through the standard assert path (-UNDEBUG); no silent substitutions exist.

**Preconditions.** cases compile small in-memory sources through the real Parser, TypeChecker, BorrowChecker, and TirBuilder wired exactly like the driver (the parser-owned interner resolves names for the builder); the checked and borrow stages accept every case source before lowering runs.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** milliseconds per case; each case owns a fresh arena, sink, parser, and builder.

**Failure paths.** a failed assertion aborts the binary through the standard assert path (-UNDEBUG); no silent substitutions exist.

**Evidence.** the case table of tir_test.cpp runs them; main() prints one pass line per case.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a failed assertion aborts the binary through the standard assert path (-UNDEBUG); no silent substitutions exist. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   cases compile small in-memory sources through the real Parser, TypeChecker, BorrowChecker, and TirBuilder wired exactly like the driver (the parser-owned interner resolves names for the builder); the checked and borrow stages accept every case source before lowering runs.

