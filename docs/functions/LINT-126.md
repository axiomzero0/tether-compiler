# LINT-126

Runs one self-test scenario and reports pass or fail.

Source: `tools/cep_lint/src/main.cpp`.

## Tier 1: Beginner

Runs one self-test scenario and reports pass or fail.

The manifest pins exact expected finding counts per rule (50.6 item 3).

**Inputs and outputs.** The contract comes from the source comment block of
`tools/cep_lint/src/main.cpp`. On failure it does the following,
without any silent fallback: returns false on count mismatch or materialization failure.

**Preconditions.** the configuration is loaded and valid.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** One scan per scenario.

**Failure paths.** returns false on count mismatch or materialization failure.

**Evidence.** the self-test gate.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns false on count mismatch or materialization failure. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the configuration is loaded and valid.

