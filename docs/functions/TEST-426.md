# TEST-426

proves the option grammar accepts every non-option argument as one input file of the program.

Source: `tests/conformance/conformance_main.cpp`.

## Tier 1: Beginner

proves the option grammar accepts every non-option argument as one input file of the program.

multi-file programs are plain input lists; the parse contract must keep input order and file count (TTH-002 section 2.3).

**Inputs and outputs.** The contract comes from the source comment block of
`tests/conformance/conformance_main.cpp`. On failure it does the following,
without any silent fallback: a lost or reordered input path aborts through the assert contract.

**Preconditions.** arguments arrive as null-terminated CLI strings.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one option parse.

**Failure paths.** a lost or reordered input path aborts through the assert contract.

**Evidence.** the parsed input_paths of the two-file invocation.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a lost or reordered input path aborts through the assert contract. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   arguments arrive as null-terminated CLI strings.

