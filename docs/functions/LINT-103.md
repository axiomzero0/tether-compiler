# LINT-103

Expands command-line targets: explicit files always scan, directories expand through the configured globs in sorted order.

Source: `tools/cep_lint/src/scan.cpp`.

## Tier 1: Beginner

Expands command-line targets: explicit files always scan, directories expand through the configured globs in sorted order.

50.1 fixes target semantics and determinism requires sorted traversal.

**Inputs and outputs.** The contract comes from the source comment block of
`tools/cep_lint/src/scan.cpp`. On failure it does the following,
without any silent fallback: an unreadable explicit target fails with bootstrap 1; unknown explicit targets fail with bootstrap 1.

**Preconditions.** POSIX filesystem.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(tree size).

**Failure paths.** an unreadable explicit target fails with bootstrap 1; unknown explicit targets fail with bootstrap 1.

**Evidence.** target scenarios of the self-test.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** an unreadable explicit target fails with bootstrap 1; unknown explicit targets fail with bootstrap 1. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   POSIX filesystem.

