# PARSER-222

Parses one statement: let/const/static declarations (with `stack let` via parse_var_decl), assignment and expression statements, return, defer, break/continue with optional labels and values, assert/assume (contextual keywords), scope<'a> blocks, unsafe blocks, and the control-flow expressions.

Source: `hot/parser/parser_stmt.cpp`. Domain: `PARSER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

Parses one statement: let/const/static declarations (with `stack let` via parse_var_decl), assignment and expression statements, return, defer, break/continue with optional labels and values, assert/assume (contextual keywords), scope<'a> blocks, unsafe blocks, and the control-flow expressions.

TTH-002 13.10/13.11 plus the TTH-017 binding decisions: `var` is reserved-rejected, compound assignments rejected, `assert`/`assume` are contextual statement heads, `scope<'a> { }` is a lifetime-scoped block.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/parser/parser_stmt.cpp`. On failure it does the following,
without any silent fallback: every malformed form emits its rule-specific parse_* diagnostic; reserved forms emit parse_reserved_construct and mark the statement expr_error.

**Preconditions.** struct literals are allowed in statement position (deterministic rule documented on parse_struct_literal); match scrutinees and for iterables disallow them so `{` starts the body.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(statement tokens).

**Failure paths.** every malformed form emits its rule-specific parse_* diagnostic; reserved forms emit parse_reserved_construct and mark the statement expr_error.

**Evidence.** statement, label, scope, assert, and reserved-rejection cases in tests/unit/parser/parser_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** every malformed form emits its rule-specific parse_* diagnostic; reserved forms emit parse_reserved_construct and mark the statement expr_error. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   every malformed form emits its rule-specific parse_* diagnostic; reserved forms emit parse_reserved_construct and mark the statement expr_error.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: struct literals are allowed in statement position (deterministic rule documented on parse_struct_literal); match scrutinees and for iterables disallow them so `{` starts the body.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: struct literals are allowed in statement position (deterministic rule documented on parse_struct_literal); match scrutinees and for iterables disallow them so `{` starts the body.

