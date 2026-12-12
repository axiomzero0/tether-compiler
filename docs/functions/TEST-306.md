# TEST-306

proves exit codes: a valid source succeeds and a let without annotation exits with diagnostics while the sink retains the record.

Source: `tests/unit/codegen/codegen_test.cpp`.

## Tier 1: Beginner

proves exit codes: a valid source succeeds and a let without annotation exits with diagnostics while the sink retains the record.

the driver contract maps pipeline failure to ExitCode::diagnostics with the diagnostic routed to the supplied sink (TTH-002 section 15.3).

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/codegen/codegen_test.cpp`. On failure it does the following,
without any silent fallback: the case fails on wrong exit codes, a silent sink, or a missing type-annotation diagnostic.

**Preconditions.** parse_missing_type_annotation is the rule for an unannotated let.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** two pipeline runs.

**Failure paths.** the case fails on wrong exit codes, a silent sink, or a missing type-annotation diagnostic.

**Evidence.** driver exit-code table of include/tether/driver/driver.hpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** the case fails on wrong exit codes, a silent sink, or a missing type-annotation diagnostic. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   parse_missing_type_annotation is the rule for an unannotated let.

