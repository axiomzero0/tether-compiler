# PARSER-123

Parses an extern block into a container of external function declarations with their ABI string.

Source: `hot/parser/parser_decls_items.cpp`.

## Tier 1: Beginner

Parses an extern block into a container of external function declarations with their ABI string.

TTH-002 section 13.8 fixes `extern "abi" { fn ...; }`; there is no dedicated extern-block AST node, so the block is a mod_decl container whose name id is the interned ABI text. The extern keyword and ABI string are consumed by parse_item.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_decls_items.cpp`. On failure it does the following,
without any silent fallback: a missing ABI string emits parse_expected_token; missing function semicolons emit parse_missing_fn_body; a missing brace emits parse_missing_block_brace.

**Preconditions.** the caller consumed the extern keyword and optional ABI string; attributes on the block were consumed by the caller.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(external functions).

**Failure paths.** a missing ABI string emits parse_expected_token; missing function semicolons emit parse_missing_fn_body; a missing brace emits parse_missing_block_brace.

**Evidence.** extern-block case in the parser tests.

**Microarchitectural notes.** This function is a translation stage of the
Tether compiler pipeline: its cost is dominated by the arena-allocated
instructions it emits and by the LLVM lowering that consumes them. It performs
no hidden dynamic allocation beyond the documented arena budget and no I/O,
so its worst case is the documented complexity above on every input shape.


## Silent Failure Checklist

1. **Fallbacks.** a missing ABI string emits parse_expected_token; missing function semicolons emit parse_missing_fn_body; a missing brace emits parse_missing_block_brace. There is no slow path that substitutes a partial
   result: a failure is a counted diagnostic, never a silent default.
2. **Truncation.** Narrowing conversions would appear in the FAILURE line
   above; none are documented for this function.
3. **Wrapping.** Overflow behavior, if part of the contract, is stated in the
   FAILURE line; arithmetic that can overflow in the 0.1 pipeline lowers
   through the checked operators that trap through `tether_panic`.
4. **Error codes.** Every fallible operation this function performs is checked
   against its documented failure contract; the assumptions it makes are:
   the caller consumed the extern keyword and optional ABI string; attributes on the block were consumed by the caller.

