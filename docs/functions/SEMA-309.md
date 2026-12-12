# SEMA-309

Resolves a value name through locals, then globals, then functions, checking visibility.

Source: `cold/sema/typecheck_call.cpp`.

## Tier 1: Beginner

Resolves a value name through locals, then globals, then functions, checking visibility.

One deterministic resolution order prevents ambiguous shadowing and enforces module privacy.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/sema/typecheck_call.cpp`. On failure it does the following,
without any silent fallback: emits name_visibility for private breaches and name_undefined when unresolved.

**Preconditions.** declaration registration completed.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(scopes + globals + functions).

**Failure paths.** emits name_visibility for private breaches and name_undefined when unresolved.

**Evidence.** resolution tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** emits name_visibility for private breaches and name_undefined when unresolved. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   declaration registration completed.

