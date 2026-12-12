# PARSER-122

Parses one full function declaration: name, generics, parameters, return type, effects clause or #[effects(...)] attribute, contracts, and body or prototype.

Source: `hot/parser/parser_decls_fns.cpp`.

## Tier 1: Beginner

Parses one full function declaration: name, generics, parameters, return type, effects clause or #[effects(...)] attribute, contracts, and body or prototype.

TTH-002 section 13.4 makes the effects clause mandatory (PAR-003) and the attribute form an accepted normalization into FnDecl::effects_mask.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_fns.cpp`. On failure it does the following,
without any silent fallback: a missing arrow emits parse_missing_return_type, a missing effects clause emits parse_missing_effects, a missing body brace emits parse_missing_fn_body; each failure leaves an explicitly null or error slot.

**Preconditions.** the fn keyword is current; unsafe/const/extern flags and the ABI id arrive from the caller; attribute-supplied effects merge into the mask.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(signature + body) with one node per param, generic, and contract.

**Failure paths.** a missing arrow emits parse_missing_return_type, a missing effects clause emits parse_missing_effects, a missing body brace emits parse_missing_fn_body; each failure leaves an explicitly null or error slot.

**Evidence.** PAR-002, PAR-003, full-signature, extern, and #[effects(...)] cases in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing arrow emits parse_missing_return_type, a missing effects clause emits parse_missing_effects, a missing body brace emits parse_missing_fn_body; each failure leaves an explicitly null or error slot. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the fn keyword is current; unsafe/const/extern flags and the ABI id arrive from the caller; attribute-supplied effects merge into the mask.

