# PARSER-106

Parses the generic parameter list: type parameters with `+`-separated bounds, lifetime parameters, and const parameters.

Source: `hot/parser/parser_decls_types.cpp`.

## Tier 1: Beginner

Parses the generic parameter list: type parameters with `+`-separated bounds, lifetime parameters, and const parameters.

TTH-002 section 13.5 fixes the three parameter kinds; lifetime ids must land on the canonical names.hpp lifetime range for sema.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_types.cpp`. On failure it does the following,
without any silent fallback: a malformed parameter emits parse_invalid_generic_argument and recovers at a comma or closing angle; nested `>>` is split by expect_gt.

**Preconditions.** the caller consumed nothing; the list is optional and returns null when absent.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(generic parameters + bounds).

**Failure paths.** a malformed parameter emits parse_invalid_generic_argument and recovers at a comma or closing angle; nested `>>` is split by expect_gt.

**Evidence.** generic-parameter cases in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a malformed parameter emits parse_invalid_generic_argument and recovers at a comma or closing angle; nested `>>` is split by expect_gt. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the caller consumed nothing; the list is optional and returns null when absent.

