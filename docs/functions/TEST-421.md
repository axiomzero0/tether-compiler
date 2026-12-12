# TEST-421

proves multi-file compilation end to end through the real driver: two input files form one program, the pub-plus-import call resolves, and the merged IR carries both files' symbols.

Source: `tests/conformance/conformance_main.cpp`.

## Tier 1: Beginner

proves multi-file compilation end to end through the real driver: two input files form one program, the pub-plus-import call resolves, and the merged IR carries both files' symbols.

multi-file is the 0.1 compilation mode for any program that spans sources (TTH-002 sections 2.3 and 13.2); the driver rows pin the CLI contract the unit tests cannot reach.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a nonzero exit, a missing symbol from either file, or a wrong exit code aborts through the assert contract.

**Preconditions.** the lib file is listed before the main file; the merged output is one textual IR module.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two file writes plus one full pipeline run plus one output read.

**Failure paths.** a nonzero exit, a missing symbol from either file, or a wrong exit code aborts through the assert contract.

**Evidence.** define i32 @add and define i32 @run in the emitted IR under a fresh /tmp root.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a nonzero exit, a missing symbol from either file, or a wrong exit code aborts through the assert contract. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the lib file is listed before the main file; the merged output is one textual IR module.

