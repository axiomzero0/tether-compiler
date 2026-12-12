# DRIVER-103

Reads the input files and runs the program pipeline with the caller-supplied diagnostic sink.

Source: `cold/driver/driver.cpp`.

## Tier 1: Beginner

Reads the input files and runs the program pipeline with the caller-supplied diagnostic sink.

programmatic callers own diagnostic routing; only the CLI entry prints to stderr.

**Inputs and outputs.** The contract comes from the source comment block of
`cold/driver/driver.cpp`. On failure it does the following,
without any silent fallback: io_error on unreadable input; capacity when a file exceeds k_max_source_bytes.

**Preconditions.** the input paths name regular files; the caller's sink outlives the call.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(total file size) plus pipeline cost.

**Failure paths.** io_error on unreadable input; capacity when a file exceeds k_max_source_bytes.

**Evidence.** the conformance file cases pin the shared pipeline and exit codes.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** io_error on unreadable input; capacity when a file exceeds k_max_source_bytes. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the input paths name regular files; the caller's sink outlives the call.

