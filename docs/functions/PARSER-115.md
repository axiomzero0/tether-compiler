# PARSER-115

Seeds the canonical compiler vocabulary so every names.hpp constant resolves to its declared id and user text interns at kFirstUserNameId or above.

Source: `hot/parser/parser_decls.cpp`.

## Tier 1: Beginner

Seeds the canonical compiler vocabulary so every names.hpp constant resolves to its declared id and user text interns at kFirstUserNameId or above.

Sema compares declaration, lifetime, and attribute ids against names.hpp constants, so the parser's own interner must reproduce the pipeline seeding contract exactly. External linkage because the Parser constructor (parser.cpp) calls it.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls.cpp`. On failure it does the following,
without any silent fallback: intern failures surface through later interner exhaustion reporting; each slot receives exactly one entry because a duplicate spelling returns an earlier id and its slot is refilled with an unreachable placeholder.

**Preconditions.** the interner was reserved with capacity for at least kFirstUserNameId entries before this call.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(kFirstUserNameId * table size) startup scans plus one intern per slot; placeholders use bytes that valid source text can never contain.

**Failure paths.** intern failures surface through later interner exhaustion reporting; each slot receives exactly one entry because a duplicate spelling returns an earlier id and its slot is refilled with an unreachable placeholder.

**Evidence.** parser_test asserts the first user identifier interns at exactly builtin::kFirstUserNameId and that builtin spellings resolve to their names.hpp ids.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** intern failures surface through later interner exhaustion reporting; each slot receives exactly one entry because a duplicate spelling returns an earlier id and its slot is refilled with an unreachable placeholder. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the interner was reserved with capacity for at least kFirstUserNameId entries before this call.

