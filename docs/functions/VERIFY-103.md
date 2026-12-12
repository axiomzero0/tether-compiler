# VERIFY-103

The Profile C discharge gate over the manifest, the verdict map,

Source: `cold/verify/verify_write.cpp`.

## Tier 1: Beginner

The Profile C discharge gate over the manifest, the verdict map,

Profile C fails compilation unless every required obligation

**Inputs and outputs.** The contract comes from the source comment block of
`cold/verify/verify_write.cpp`. On failure it does the following,
without any silent fallback: emits verify_missing_verdicts, verify_unproven_obligation, or

**Preconditions.** verdict ids match obligation ids exactly; assumption payloads

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(obligations + assumptions x authorized).

**Failure paths.** emits verify_missing_verdicts, verify_unproven_obligation, or

**Evidence.** gate unit cases in tests/unit/verify/verify_test.cpp; the

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits verify_missing_verdicts, verify_unproven_obligation, or There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   verdict ids match obligation ids exactly; assumption payloads

