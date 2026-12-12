# PARSER-223

Branching expressions of the parser: if/else chains with parenthesized conditions, match expressions with guarded arms, one-arm parsing, and malformed-arm recovery. Loops, exits, defer, unsafe, const blocks, and the self/copy/drop forms live in parser_flow.cpp.

Source: `hot/parser/parser_control.cpp`.

## Tier 1: Beginner

Branching expressions of the parser: if/else chains with parenthesized conditions, match expressions with guarded arms, one-arm parsing, and malformed-arm recovery. Loops, exits, defer, unsafe, const blocks, and the self/copy/drop forms live in parser_flow.cpp.

TTH-002 sections 13.4 and 13.10 fix the branching forms and PAR-006/PAR-008 fix their rejection and recovery behavior; isolating them from the former parser_expr.cpp unit keeps every hot translation unit under the CEP-0 line bound.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_control.cpp`. On failure it does the following,
without any silent fallback: every malformed form emits its rule-specific parse_* diagnostic and yields an explicitly invalid or partially filled node; match recovery always consumes at least one token so the arm loop cannot stall.

**Preconditions.** the block, pattern, and expression parsers are Parser members defined in sibling translation units; match scrutinees parse without struct literals so `{` always starts the arms.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(control tokens) with recursion bounded by k_max_parse_depth; one arena node per form and one cell per arm.

**Failure paths.** every malformed form emits its rule-specific parse_* diagnostic and yields an explicitly invalid or partially filled node; match recovery always consumes at least one token so the arm loop cannot stall.

**Evidence.** if/else and match cases of tests/unit/parser/parser_test.cpp (PAR-006, PAR-008).

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** every malformed form emits its rule-specific parse_* diagnostic and yields an explicitly invalid or partially filled node; match recovery always consumes at least one token so the arm loop cannot stall. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the block, pattern, and expression parsers are Parser members defined in sibling translation units; match scrutinees parse without struct literals so `{` always starts the arms.

