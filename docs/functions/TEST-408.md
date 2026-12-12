# TEST-408

runs every conformance case in table order and prints one pass line plus the total.

Source: `tests/conformance/conformance_main.cpp`.

## Tier 1: Beginner

runs every conformance case in table order and prints one pass line plus the total.

the evidence contract is the printed pass count in deterministic table order.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a failed assertion inside a case aborts the program before the summary line prints.

**Preconditions.** kCheckCases lists every case function of this program exactly once.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one printf per case.

**Failure paths.** a failed assertion inside a case aborts the program before the summary line prints.

**Evidence.** the "passed 13 conformance cases" summary line of this binary.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a failed assertion inside a case aborts the program before the summary line prints. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   kCheckCases lists every case function of this program exactly once.

