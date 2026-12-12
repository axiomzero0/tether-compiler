# LINT-119

Compiles a configuration pattern into a RegexBox, tracking the disabled and valid states.

Source: `tools/cep_lint/src/scan.cpp`.

## Tier 1: Beginner

Compiles a configuration pattern into a RegexBox, tracking the disabled and valid states.

Patterns are data; a disabled or invalid box never matches so a broken pattern cannot silently pass.

**Inputs and outputs.** The contract comes from the source comment block of
`tools/cep_lint/src/scan.cpp`. On failure it does the following,
without any silent fallback: returns false when std::regex rejects the pattern (bootstrap 8).

**Preconditions.** ECMAScript grammar.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** One compile per pattern.

**Failure paths.** returns false when std::regex rejects the pattern (bootstrap 8).

**Evidence.** bootstrap code 8 scenario.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns false when std::regex rejects the pattern (bootstrap 8). There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   ECMAScript grammar.

