# TEST-125

Runs the full generation path: front end, engine construction with the interner resolver, and generate().

Source: `tests/unit/verify/verify_test.cpp`.

## Tier 1: Beginner

Runs the full generation path: front end, engine construction with the interner resolver, and generate().

generation cases must observe the manifest exactly as the driver produces it between checking and lowering.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/verify/verify_test.cpp`. On failure it does the following,
without any silent fallback: a failed front-end assert aborts before generation; the manifest is returned regardless of sink state.

**Preconditions.** the session outlives the call so the parser interner backs every display name.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** one front-end pass plus one bounded walk per contracted function.

**Failure paths.** a failed front-end assert aborts before generation; the manifest is returned regardless of sink state.

**Evidence.** used by the generation cases of this program.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a failed front-end assert aborts before generation; the manifest is returned regardless of sink state. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the session outlives the call so the parser interner backs every display name.

