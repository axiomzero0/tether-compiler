# DIAG-001

Concrete DiagSink implementation with deterministic sorted storage, canonical diagnostic text, and collection helpers.

Source: `include/tether/core/diag_sink.hpp`.

## Tier 1: Beginner

Concrete DiagSink implementation with deterministic sorted storage, canonical diagnostic text, and collection helpers.

Compiler stages and unit tests need one bounded, order-stable diagnostic record plus a canonical text rendering (TTH-002 section 15.3).

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/core/diag_sink.hpp`. On failure it does the following,
without any silent fallback: none; storage is capped at kMaxStoredDiagnostics and further records are still counted but not retained.

**Preconditions.** one sink instance per compilation; records are appended from a single thread; the message table covers every DiagId.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(n) sorted insert per record on a bounded vector; one string allocation per format call; counting is allocation-free.

**Failure paths.** none; storage is capped at kMaxStoredDiagnostics and further records are still counted but not retained.

**Evidence.** sema unit tests assert diagnostic ids through this sink; conformance tests render its text form.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; storage is capped at kMaxStoredDiagnostics and further records are still counted but not retained. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   one sink instance per compilation; records are appended from a single thread; the message table covers every DiagId.

