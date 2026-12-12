# CORE-004

Compile-time limits for lexer, parser, and semantic analysis depths and capacities.

Source: `include/tether/core/limits.hpp`.

## Tier 1: Beginner

Compile-time limits for lexer, parser, and semantic analysis depths and capacities.

Every hot-path search and recursion depth must be bounded and the bound must be a named constant, not a magic number (Law 7; TTH-017 OQ-052).

**Inputs and outputs.** The contract comes from the source comment block of
`include/tether/core/limits.hpp`. On failure it does the following,
without any silent fallback: static_assert range checks at compile time; runtime exhaustion emits driver_capacity_exceeded.

**Preconditions.** limits fit a 64-bit host with the default 256 MiB arena reservation.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** compile-time constants only.

**Failure paths.** static_assert range checks at compile time; runtime exhaustion emits driver_capacity_exceeded.

**Evidence.** unit tests assert boundary behavior at each limit.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** static_assert range checks at compile time; runtime exhaustion emits driver_capacity_exceeded. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   limits fit a 64-bit host with the default 256 MiB arena reservation.

