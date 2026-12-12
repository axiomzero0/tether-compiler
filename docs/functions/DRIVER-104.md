# DRIVER-104

Parses the CLI arguments and maps the driver result to the process exit status.

Source: `cold/driver/main.cpp`.

## Tier 1: Beginner

Parses the CLI arguments and maps the driver result to the process exit status.

driver exit codes become the process exit status only here.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/driver/main.cpp`. On failure it does the following,
without any silent fallback: a usage parse prints the option summary and returns the parsed error code.

**Preconditions.** argv points to the process command line.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** constant beyond the pipeline.

**Failure paths.** a usage parse prints the option summary and returns the parsed error code.

**Evidence.** conformance usage and version cases.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a usage parse prints the option summary and returns the parsed error code. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   argv points to the process command line.

