# SEMA-002

Internal analysis state, declaration tables, and cross-unit helper contracts shared by the three type-checker translation units.

Source: `include/tether/sema/typecheck_internal.hpp`.

## Tier 1: Beginner

Internal analysis state, declaration tables, and cross-unit helper contracts shared by the three type-checker translation units.

The checker is split across typecheck.cpp (entry, walk, model, scopes), typecheck_types.cpp (canonical types, decl registration, visibility, conversions), and typecheck_expr.cpp (statements, expressions, patterns, effects); they share one state object and one deterministic helper surface.

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/sema/typecheck_internal.hpp`. On failure it does the following,
without any silent fallback: none; the header declares contracts only; failures surface as diagnostics through the state sink.

**Preconditions.** one state per check() invocation, arena-backed and freed with the arena; vectors inside the state are bounded by the module size and the instantiation budget (core/limits.hpp).

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one arena allocation per state and per canonical type; vector growth bounded by module size.

**Failure paths.** none; the header declares contracts only; failures surface as diagnostics through the state sink.

**Evidence.** unit tests tests/unit/sema/typecheck_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** none; the header declares contracts only; failures surface as diagnostics through the state sink. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   one state per check() invocation, arena-backed and freed with the arena; vectors inside the state are bounded by the module size and the instantiation budget (core/limits.hpp).

