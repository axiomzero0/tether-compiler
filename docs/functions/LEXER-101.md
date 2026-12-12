# LEXER-101

reserves the entry array and the power-of-two bucket array for at most max_entries interned texts from the arena and zeroes the buckets.

Source: `hot/lexer/interner.cpp`.

## Tier 1: Beginner

reserves the entry array and the power-of-two bucket array for at most max_entries interned texts from the arena and zeroes the buckets.

the lexer must know upfront that interning cannot grow without bound; every failure to reserve is a hard, visible capacity result (Law 7).

**Inputs and outputs.** The contract comes from the source comment block of
`hot/lexer/interner.cpp`. On failure it does the following,
without any silent fallback: returns false when max_entries is zero, exceeds k_max_interner_entries, or either arena allocation fails; on failure the interner stays unusable and every later intern returns k_invalid_id.

**Preconditions.** called before any intern call; the arena outlives the interner.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(bucket count) zero-fill plus two arena allocations at reserve time.

**Failure paths.** returns false when max_entries is zero, exceeds k_max_interner_entries, or either arena allocation fails; on failure the interner stays unusable and every later intern returns k_invalid_id.

**Evidence.** interner reserve, round-trip, and exhaustion cases of tests/unit/lexer/lexer_test.cpp.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** returns false when max_entries is zero, exceeds k_max_interner_entries, or either arena allocation fails; on failure the interner stays unusable and every later intern returns k_invalid_id. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   called before any intern call; the arena outlives the interner.

