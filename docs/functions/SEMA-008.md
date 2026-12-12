# SEMA-008

Name resolution, explicit type checking, effect checking, and match exhaustiveness analysis (TTH-003, TTH-007, TTH-016).

Source: `include/tether/sema/typecheck.hpp`.

## Tier 1: Beginner

Name resolution, explicit type checking, effect checking, and match exhaustiveness analysis (TTH-003, TTH-007, TTH-016).

Tether performs full compiler analysis but never inference; this stage validates every declared type, effect, and pattern and rejects reserved constructs.

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/sema/typecheck.hpp`. On failure it does the following,
without any silent fallback: emits type_*/name_*/effect_*/match_* diagnostics; a failed check yields an error count above zero and no downstream lowering.

**Preconditions.** AST comes from the parser without fatal errors; the checked model is consumed by the borrow checker and the TIR builder.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(AST nodes) per pass; bounded instantiation budget per TTH-014-OQ-052.

**Failure paths.** emits type_*/name_*/effect_*/match_* diagnostics; a failed check yields an error count above zero and no downstream lowering.

**Evidence.** unit tests tests/unit/sema/; conformance tests SYN-001 through SYN-003.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits type_*/name_*/effect_*/match_* diagnostics; a failed check yields an error count above zero and no downstream lowering. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   AST comes from the parser without fatal errors; the checked model is consumed by the borrow checker and the TIR builder.

