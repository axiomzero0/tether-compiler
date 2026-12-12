# LINT-116

Resolves the message of a rule with {rule} and {detail} substitution.

Source: `tools/cep_lint/src/config.cpp`.

## Tier 1: Beginner

Resolves the message of a rule with {rule} and {detail} substitution.

Output text comes from configuration data, not from check code.

**Inputs and outputs.** The contract comes from the source comment block of
`tools/cep_lint/src/config.cpp`. On failure it does the following,
without any silent fallback: falls back to the rule key when no template exists.

**Preconditions.** none.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(message bytes).

**Failure paths.** falls back to the rule key when no template exists.

**Evidence.** finding lines of every scan.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** falls back to the rule key when no template exists. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   none.

