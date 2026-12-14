# PARSER-236

Parses closures with explicit captures: `[move]? `|`` capture-params ``|`` with copy/move/ref/ref-mut modes per item, optional `-> Type`, and a block or expression body.

Source: `hot/parser/parser_closure.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses closures with explicit captures: `[move]? `|`` capture-params ``|`` with copy/move/ref/ref-mut modes per item, optional `-> Type`, and a block or expression body.

TTH-002 leaves the closure grammar open (13.12 amendment in TTH-017); 0.1 fixes the Rust-style pipes with mode-prefixed explicit captures, and `move ||` grants the move-all form.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_closure.cpp`. On failure it does the following,
without any silent fallback: a missing closing pipe emits parse_expected_token; capture-list failures surface through parse_capture_list.

**Preconditions.** param types after `:` are parsed and discarded (no AST slot, documented gap); the body block is stored void* in Expr::body.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(captures + body).

**Failure paths.** a missing closing pipe emits parse_expected_token; capture-list failures surface through parse_capture_list.

**Evidence.** closure-with-explicit-captures case in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** a missing closing pipe emits parse_expected_token; capture-list failures surface through parse_capture_list. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   a missing closing pipe emits parse_expected_token; capture-list failures surface through parse_capture_list.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: param types after `:` are parsed and discarded (no AST slot, documented gap); the body block is stored void* in Expr::body.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: param types after `:` are parsed and discarded (no AST slot, documented gap); the body block is stored void* in Expr::body.

