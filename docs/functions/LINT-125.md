# LINT-125

Parses arguments, loads the configuration, and dispatches to the scan or self-test path.

Source: `tools/cep_lint/src/main.cpp`.

## Tier 1: Beginner

Parses arguments, loads the configuration, and dispatches to the scan or self-test path.

50.1 fixes the invocation contract and exit codes.

**Inputs and outputs.** The contract comes from the source comment block of
`tools/cep_lint/src/main.cpp`. On failure it does the following,
without any silent fallback: usage errors exit 3; bootstrap failures exit 2.

**Preconditions.** none.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** Argument-linear plus pipeline cost.

**Failure paths.** usage errors exit 3; bootstrap failures exit 2.

**Evidence.** the CLI gate commands.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** usage errors exit 3; bootstrap failures exit 2. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   none.

