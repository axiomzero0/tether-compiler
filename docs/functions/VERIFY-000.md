# VERIFY-000

The verification engine surface (TTH-006): proof-obligation and trusted-assumption records, generation from a checked program, deterministic manifest writing, verdict loading, and the Profile C discharge gate.

Source: `include/tether/verify/verify.hpp`.

## Tier 1: Beginner

The verification engine surface (TTH-006): proof-obligation and trusted-assumption records, generation from a checked program, deterministic manifest writing, verdict loading, and the Profile C discharge gate.

Profiles B and C require obligations generated from contract clauses (requires, ensures, decreases) with one defined meaning; the engine encodes them as bounded SMT-LIB2 queries per CEP-SMT-01 and gates compilation on discharged verdicts.

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/verify/verify.hpp`. On failure it does the following,
without any silent fallback: generation returns a manifest that records unsupported constructs instead of guessing; writing reports io failure; Profile C gating emits verify_* diagnostics for undischarged or unauthorized items.

**Preconditions.** the type checker and borrow checker accepted the program; contract payloads are bool-typed (SEMA-114); the name resolver outlives the call.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one bounded symbolic walk per contracted function; query files are plain text.

**Failure paths.** generation returns a manifest that records unsupported constructs instead of guessing; writing reports io failure; Profile C gating emits verify_* diagnostics for undischarged or unauthorized items.

**Evidence.** tests/unit/verify/verify_test.cpp; the conformance profile cases; the verification harness in verification/.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** generation returns a manifest that records unsupported constructs instead of guessing; writing reports io failure; Profile C gating emits verify_* diagnostics for undischarged or unauthorized items. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the type checker and borrow checker accepted the program; contract payloads are bool-typed (SEMA-114); the name resolver outlives the call.

