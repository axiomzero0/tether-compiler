# DIAG-102

CountingSink with deterministically sorted diagnostic storage, the canonical message table, and the text formatter.

Source: `cold/core/diag.cpp`.

## Tier 1: Beginner

CountingSink with deterministically sorted diagnostic storage, the canonical message table, and the text formatter.

Diagnostics must be reproducible byte-for-byte across runs and named by exact rule id (TTH-002 section 15.3).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/core/diag.cpp`. On failure it does the following,
without any silent fallback: none; retained-record overflow drops the record but keeps the counts; no exception escapes this unit.

**Preconditions.** records arrive from a single thread; Diagnostic values are trivially copyable; the message table is complete over DiagId.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** bounded vector of at most kMaxStoredDiagnostics records; O(n) sorted insert per emit; one small string per formatted diagnostic.

**Failure paths.** none; retained-record overflow drops the record but keeps the counts; no exception escapes this unit.

**Evidence.** tests/unit/core/diag_test.cpp asserts counting, ordering, retention, and text rendering through this sink.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; retained-record overflow drops the record but keeps the counts; no exception escapes this unit. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   records arrive from a single thread; Diagnostic values are trivially copyable; the message table is complete over DiagId.

