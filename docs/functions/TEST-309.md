# TEST-309

proves a three-arm match lowers to an icmp comparison chain and that every block terminates, as witnessed by module verification acceptance.

Source: `tests/unit/codegen/codegen_test.cpp`.

## Tier 1: Beginner

proves a three-arm match lowers to an icmp comparison chain and that every block terminates, as witnessed by module verification acceptance.

the match chain must test arm literals in order (TTH-016) and the LLVM verifier only accepts a module whose blocks are terminated.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/codegen/codegen_test.cpp`. On failure it does the following,
without any silent fallback: the case fails when the run does not verify or the icmp chain is missing.

**Preconditions.** matching on a parameter keeps the comparisons live at O0.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline run plus one file read.

**Failure paths.** the case fails when the run does not verify or the icmp chain is missing.

**Evidence.** TTH-016 match lowering; verifier acceptance is the termination proof.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** the case fails when the run does not verify or the icmp chain is missing. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   matching on a parameter keeps the comparisons live at O0.

