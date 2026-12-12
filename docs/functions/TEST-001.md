# TEST-001

Shared case-table runner for the standalone unit-test programs.

Source: `tests/unit/test_case.hpp`.

## Tier 1: Beginner

Shared case-table runner for the standalone unit-test programs.

Every component ships its own test program with a deterministic case table; one runner keeps output stable and sortable.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/test_case.hpp`. On failure it does the following,
without any silent fallback: a failing case aborts through the assert contract compiled into tests (-UNDEBUG).

**Preconditions.** case functions never throw; failures stop the process via assert.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** constant per case.

**Failure paths.** a failing case aborts through the assert contract compiled into tests (-UNDEBUG).

**Evidence.** all tests/unit programs.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a failing case aborts through the assert contract compiled into tests (-UNDEBUG). There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   case functions never throw; failures stop the process via assert.

