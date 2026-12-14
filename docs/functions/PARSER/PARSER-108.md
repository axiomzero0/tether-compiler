# PARSER-108

Parses an extern block into a container of external function declarations with their ABI string.

Source: `hot/parser/parser_decls_items.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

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

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing ABI string emits parse_expected_token; missing function semicolons emit parse_missing_fn_body; a missing brace emits parse_missing_block_brace. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing ABI string emits parse_expected_token; missing function semicolons emit parse_missing_fn_body; a missing brace emits parse_missing_block_brace.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: the caller consumed the extern keyword and optional ABI string; attributes on the block were consumed by the caller.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: the caller consumed the extern keyword and optional ABI string; attributes on the block were consumed by the caller.

