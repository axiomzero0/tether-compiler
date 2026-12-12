# PARSER-113

Parses the parameter list of a function declaration, including bare, shared, and mutable self receivers.

Source: `hot/parser/parser_decls_fns.cpp`.

## Tier 1: Beginner

Parses the parameter list of a function declaration, including bare, shared, and mutable self receivers.

TTH-002 section 13.4 fixes `identifier : type` parameters; receiver encodings ride Param::self_kind for sema.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_fns.cpp`. On failure it does the following,
without any silent fallback: a missing name or annotation emits parse_expected_token or parse_missing_type_annotation with a type_error slot; the list recovers at commas.

**Preconditions.** the opening parenthesis is current and consumed here.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(parameters).

**Failure paths.** a missing name or annotation emits parse_expected_token or parse_missing_type_annotation with a type_error slot; the list recovers at commas.

**Evidence.** parameter-list and self-receiver cases in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing name or annotation emits parse_expected_token or parse_missing_type_annotation with a type_error slot; the list recovers at commas. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the opening parenthesis is current and consumed here.

