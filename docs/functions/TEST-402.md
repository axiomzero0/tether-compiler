# TEST-402

proves the golden hello.tth fixture compiles end to end from disk and its IR carries the expected lowering shapes.

Source: `tests/conformance/conformance_main.cpp`.

## Tier 1: Beginner

proves the golden hello.tth fixture compiles end to end from disk and its IR carries the expected lowering shapes.

the fixture is the reference accept case: parameters, checked add, let mut assignment, an if/else join value, a three-arm match, and explicit return must all survive the real pipeline.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: the case fails on any nonzero exit, any diagnostic, or a missing IR pattern.

**Preconditions.** the emitted textual IR is written to the working directory.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline run plus one file read.

**Failure paths.** the case fails on any nonzero exit, any diagnostic, or a missing IR pattern.

**Evidence.** golden fixture tests/golden/fixtures/hello.tth.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** the case fails on any nonzero exit, any diagnostic, or a missing IR pattern. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the emitted textual IR is written to the working directory.

