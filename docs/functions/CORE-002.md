# CORE-002

Diagnostic identifiers, severities, records, and the sink interface used by every compiler stage.

Source: `include/tether/core/diag.hpp`.

## Tier 1: Beginner

Diagnostic identifiers, severities, records, and the sink interface used by every compiler stage.

The specification requires deterministic, machine-readable diagnostics that name the exact rule violated (TTH-002 section 15.3).

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/core/diag.hpp`. On failure it does the following,
without any silent fallback: none; the sink interface returns void, the pipeline counts findings.

**Preconditions.** Diagnostic text is UTF-8; identifiers are stable across the 0.1 release.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** value types and one virtual call per emitted diagnostic; no allocation inside the record.

**Failure paths.** none; the sink interface returns void, the pipeline counts findings.

**Evidence.** unit tests tests/unit/core/diag_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; the sink interface returns void, the pipeline counts findings. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   Diagnostic text is UTF-8; identifiers are stable across the 0.1 release.

