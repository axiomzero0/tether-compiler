# TEST-9

A literal-arm match lowers to a terminated scrutinee block branching into the first arm test, cmp_eq comparisons per literal arm, a reachable wildcard body, and a final chain block ending in unreachable.

Source: `tests/unit/ir/tir_cases.cpp`.

## Tier 1: Beginner

A literal-arm match lowers to a terminated scrutinee block branching into the first arm test, cmp_eq comparisons per literal arm, a reachable wildcard body, and a final chain block ending in unreachable.

Match lowering is a decision chain of terminated blocks with a reachable wildcard body.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/ir/tir_cases.cpp`. On failure it does the following,
without any silent fallback: a failed assert aborts the binary before the case's pass line prints.

**Preconditions.** exactly one block ends in unreachable and the wildcard body is a branch target.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one pipeline pass over a six-line match source.

**Failure paths.** a failed assert aborts the binary before the case's pass line prints.

**Evidence.** the pass line "match_decision_chain" printed by this program's main.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a failed assert aborts the binary before the case's pass line prints. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   exactly one block ends in unreachable and the wildcard body is a branch target.

