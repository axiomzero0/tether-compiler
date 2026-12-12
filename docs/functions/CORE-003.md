# CORE-003

Bump allocation arena with fixed up-front capacity for hot-path compiler data.

Source: `include/tether/core/arena.hpp`.

## Tier 1: Beginner

Bump allocation arena with fixed up-front capacity for hot-path compiler data.

CEP-0 hot code forbids dynamic allocation after initialization; all node storage is reserved at construction and exhaustion is a hard error (TTH-RULE-001).

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/core/arena.hpp`. On failure it does the following,
without any silent fallback: allocation beyond reserved capacity returns null and the caller emits driver_capacity_exceeded; no hidden growth.

**Preconditions.** single-threaded use per arena instance; total reserved capacity is configured before parsing begins.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1) bump per allocation; one block reservation at construction; no per-object free.

**Failure paths.** allocation beyond reserved capacity returns null and the caller emits driver_capacity_exceeded; no hidden growth.

**Evidence.** unit tests tests/unit/core/arena_test.cpp; bounded-property check tools/verify/verify_arena.py.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** allocation beyond reserved capacity returns null and the caller emits driver_capacity_exceeded; no hidden growth. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   single-threaded use per arena instance; total reserved capacity is configured before parsing begins.

