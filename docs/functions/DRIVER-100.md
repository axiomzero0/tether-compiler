# DRIVER-100

Runs the full pipeline over the program's compilation units with one shared arena, one shared interner, and one diagnostic sink.

Source: `cold/driver/driver.cpp`.

## Tier 1: Beginner

Runs the full pipeline over the program's compilation units with one shared arena, one shared interner, and one diagnostic sink.

Every entry point (file run, in-memory run, tests) shares exactly one deterministic stage order; multi-file programs parse with file ids and resolve cross-file through one interner space (TTH-002 sections 2.3 and 3.3).

**Inputs and outputs.** The contract comes from the source comment block of
`cold/driver/driver.cpp`. On failure it does the following,
without any silent fallback: returns the mapped exit code; stops after the requested stage with a stage summary on stdout.

**Preconditions.** source bytes are valid UTF-8 within limits; the caller owns the sink lifetime.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** sum of stage costs; one arena sized from the total source length.

**Failure paths.** returns the mapped exit code; stops after the requested stage with a stage summary on stdout.

**Evidence.** conformance suite end to end including the multi-file rows.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns the mapped exit code; stops after the requested stage with a stage summary on stdout. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   source bytes are valid UTF-8 within limits; the caller owns the sink lifetime.

