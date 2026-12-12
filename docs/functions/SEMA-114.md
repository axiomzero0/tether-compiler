# SEMA-114

Typechecks the payload expressions of one function's contract clauses (TTH-006 section 4.3).

Source: `cold/sema/typecheck.cpp`.

## Tier 1: Beginner

Typechecks the payload expressions of one function's contract clauses (TTH-006 section 4.3).

Contracts must carry one defined meaning whether or not proof is enabled: the shared expression checker gives requires, ensures, and decreases payloads the single reading the verification engine later encodes.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck.cpp`. On failure it does the following,
without any silent fallback: a payload that fails expression checking inherits those diagnostics; a payload whose type is not bool emits verify_contract_not_bool.

**Preconditions.** parameter bindings are already registered in the current scope; the return type is canonical; an ensures payload binds the seeded result name only when no parameter shadows it.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(payload expressions).

**Failure paths.** a payload that fails expression checking inherits those diagnostics; a payload whose type is not bool emits verify_contract_not_bool.

**Evidence.** the contract payload cases of the sema and verification unit tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a payload that fails expression checking inherits those diagnostics; a payload whose type is not bool emits verify_contract_not_bool. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   parameter bindings are already registered in the current scope; the return type is canonical; an ensures payload binds the seeded result name only when no parameter shadows it.

