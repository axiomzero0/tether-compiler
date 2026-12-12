# PARSER-100

Parses a whole compilation unit into a Module of items with attributes and visibility.

Source: `hot/parser/parser.cpp`.

## Tier 1: Beginner

Parses a whole compilation unit into a Module of items with attributes and visibility.

TTH-017 section 16 makes the compilation unit a sequence of attributed items; the module node carries has_errors for downstream stages.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser.cpp`. On failure it does the following,
without any silent fallback: unknown tokens emit parse_expected_token and recover; arena exhaustion stops the loop; has_errors reflects any parse diagnostic.

**Preconditions.** the arena and interner were reserved; the first token was primed by the constructor.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(items) dispatch plus per-item grammar cost; one Module node and one cell per item.

**Failure paths.** unknown tokens emit parse_expected_token and recover; arena exhaustion stops the loop; has_errors reflects any parse diagnostic.

**Evidence.** tests/unit/parser/parser_test.cpp PAR-001..PAR-010 and the item-form cases.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** unknown tokens emit parse_expected_token and recover; arena exhaustion stops the loop; has_errors reflects any parse diagnostic. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the arena and interner were reserved; the first token was primed by the constructor.

