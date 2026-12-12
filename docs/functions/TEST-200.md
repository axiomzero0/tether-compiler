# TEST-200

Assert-based unit tests for the core typing and name-resolution rules of the cold sema type checker: explicit annotations, nominal versus structural unification, generic arguments and bounds, literals, struct literals, patterns, match exhaustiveness, control flow, module items, and method resolution.

Source: `tests/unit/sema/typecheck_test.cpp`.

## Tier 1: Beginner

Assert-based unit tests for the core typing and name-resolution rules of the cold sema type checker: explicit annotations, nominal versus structural unification, generic arguments and bounds, literals, struct literals, patterns, match exhaustiveness, control flow, module items, and method resolution.

Every acceptance and rejection rule of TTH-003/TTH-007/TTH-015/TTH-016 that core typing owns must be pinned by a named case; the suite is the evidence contract for the stage. The reserved-vocabulary and unsafe-authority cases live in typecheck_reserved_test.cpp, and both programs build their modules through the shared harness of typecheck_harness.hpp.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/sema/typecheck_test.cpp`. On failure it does the following,
without any silent fallback: a failed assertion aborts the binary through the standard assert path (-UNDEBUG); no silent substitutions exist.

**Preconditions.** cases build in-memory AST modules directly through the shared harness (the parser front end is a separate stage with its own suite) and run the real TypeChecker::check pipeline per module; user name ids start at kFirstUserNameId per names.hpp.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** microseconds per case; each case owns a fresh fixture arena and sink.

**Failure paths.** a failed assertion aborts the binary through the standard assert path (-UNDEBUG); no silent substitutions exist.

**Evidence.** main() prints one pass line per case and exits zero only when every assertion holds.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a failed assertion aborts the binary through the standard assert path (-UNDEBUG); no silent substitutions exist. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   cases build in-memory AST modules directly through the shared harness (the parser front end is a separate stage with its own suite) and run the real TypeChecker::check pipeline per module; user name ids start at kFirstUserNameId per names.hpp.

