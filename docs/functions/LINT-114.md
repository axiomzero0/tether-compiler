# LINT-114

Loads the self-test manifest and runs every scenario against the live configuration.

Source: `tools/cep_lint/src/main.cpp`.

## Tier 1: Beginner

Loads the self-test manifest and runs every scenario against the live configuration.

50.6 item 3 requires exact-count scenarios for every rule.

**Inputs and outputs.** The contract comes from the source comment block of
`tools/cep_lint/src/main.cpp`. On failure it does the following,
without any silent fallback: returns false when any scenario fails; a missing manifest is a bootstrap 1 failure.

**Preconditions.** the manifest lives at tools/cep_lint/tests/manifest.json relative to the working directory or the repository root.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** One scan per scenario.

**Failure paths.** returns false when any scenario fails; a missing manifest is a bootstrap 1 failure.

**Evidence.** the self-test gate.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns false when any scenario fails; a missing manifest is a bootstrap 1 failure. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the manifest lives at tools/cep_lint/tests/manifest.json relative to the working directory or the repository root.

