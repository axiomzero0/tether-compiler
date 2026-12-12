# TEST-403

proves the Profile B artifact contract (TTH-006 section 4.2): a contracted program compiles and the obligations directory holds manifest.json with the obligation of record plus the bounded query file.

Source: `tests/conformance/conformance_main.cpp`.

## Tier 1: Beginner

proves the Profile B artifact contract (TTH-006 section 4.2): a contracted program compiles and the obligations directory holds manifest.json with the obligation of record plus the bounded query file.

Profile B reports generated obligations as retainable artifacts; the on-disk manifest and query, not stdout, are the observable evidence this harness checks.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a nonzero exit, a missing manifest.json, a missing obligation record, or a missing query file aborts through the assert contract.

**Preconditions.** the obligations directory is written before emission continues; the payload text of record is the raw source slice of the requires clause.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one full pipeline run plus three file reads.

**Failure paths.** a nonzero exit, a missing manifest.json, a missing obligation record, or a missing query file aborts through the assert contract.

**Evidence.** tether.obl.bump.ensures.1 and bump.ensures.1.smt2 under a fresh /tmp root.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a nonzero exit, a missing manifest.json, a missing obligation record, or a missing query file aborts through the assert contract. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the obligations directory is written before emission continues; the payload text of record is the raw source slice of the requires clause.

