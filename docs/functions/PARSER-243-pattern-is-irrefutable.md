# PARSER-243-pattern-is-irrefutable

Parses struct-pattern fields (`name`, `mut name`, or `name : pattern`) into parallel pattern and name arrays.

Source: `hot/parser/parser_pattern_fields.cpp`.

## Tier 1: Beginner

Parses struct-pattern fields (`name`, `mut name`, or `name : pattern`) into parallel pattern and name arrays.

struct patterns pair every sub-pattern with its field name, and the parallel arrays keep that pairing explicit for sema without a std container.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_pattern_fields.cpp`. On failure it does the following,
without any silent fallback: a malformed field emits parse_invalid_pattern and stops the list; the caller consumes the closing brace.

**Preconditions.** field shorthand becomes a binding pattern carrying the field name.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(fields).

**Failure paths.** a malformed field emits parse_invalid_pattern and stops the list; the caller consumes the closing brace.

**Evidence.** struct-pattern case in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a malformed field emits parse_invalid_pattern and stops the list; the caller consumes the closing brace. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   field shorthand becomes a binding pattern carrying the field name.

