# PARSER-302

Parser core: the arena-backed list builder, construction with interner seeding, the compilation-unit driver, and the token plumbing (advance, peek, accept, expect, the split '>>' recovery, and the end-of-stream test). Diagnostics, bounds, recovery, and error slots live in parser_diag.cpp.

Source: `hot/parser/parser.cpp`.

## Tier 1: Beginner

Parser core: the arena-backed list builder, construction with interner seeding, the compilation-unit driver, and the token plumbing (advance, peek, accept, expect, the split '>>' recovery, and the end-of-stream test). Diagnostics, bounds, recovery, and error slots live in parser_diag.cpp.

TTH-002 section 15 and TTH-017 section 16 require deterministic bounded recursive descent with explicit invalid marking; the single-token cursor with one lookahead slot is the deterministic core every grammar unit builds on.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser.cpp`. On failure it does the following,
without any silent fallback: every malformed form emits a parse_* diagnostic and yields an explicitly invalid node (expr_error / type_error / null slot); arena exhaustion emits driver_capacity_exceeded once; depth beyond k_max_parse_depth emits parse_depth_exceeded.

**Preconditions.** the interner returns nonzero ids; the caller reserved the arena before construction; the lexer is built over the same source view; the declaration, statement, and expression grammars are Parser members defined in sibling units.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(tokens) time; O(depth) stack bounded by k_max_parse_depth; one arena bump per AST node and per list cell.

**Failure paths.** every malformed form emits a parse_* diagnostic and yields an explicitly invalid node (expr_error / type_error / null slot); arena exhaustion emits driver_capacity_exceeded once; depth beyond k_max_parse_depth emits parse_depth_exceeded.

**Evidence.** tests/unit/parser/parser_test.cpp covers PAR-001 through PAR-010, precedence chains, recovery, and the depth bound.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** every malformed form emits a parse_* diagnostic and yields an explicitly invalid node (expr_error / type_error / null slot); arena exhaustion emits driver_capacity_exceeded once; depth beyond k_max_parse_depth emits parse_depth_exceeded. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the interner returns nonzero ids; the caller reserved the arena before construction; the lexer is built over the same source view; the declaration, statement, and expression grammars are Parser members defined in sibling units.

