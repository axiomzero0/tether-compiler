# DRIVER-012

Compiler driver: option parsing, pipeline orchestration, and exit codes.

Source: `include/tether/driver/driver.hpp`.

## Tier 1: Beginner

Compiler driver: option parsing, pipeline orchestration, and exit codes.

The driver chains lexing, parsing, checking, borrow analysis, TIR construction, and LLVM emission with deterministic ordering and explicit failure.

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/driver/driver.hpp`. On failure it does the following,
without any silent fallback: returns nonzero exit codes on diagnostics or I/O failure; never throws across the pipeline boundary.

**Preconditions.** invoked as a command-line process; input files are trusted repository sources or user programs.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** pipeline cost is the sum of stage costs; diagnostics are printed once, sorted.

**Failure paths.** returns nonzero exit codes on diagnostics or I/O failure; never throws across the pipeline boundary.

**Evidence.** integration tests tests/conformance/; golden tests tests/golden/.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns nonzero exit codes on diagnostics or I/O failure; never throws across the pipeline boundary. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   invoked as a command-line process; input files are trusted repository sources or user programs.

