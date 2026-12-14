# LEXER-102

measures one UTF-8 sequence at an offset, rejecting overlong leads, stray continuation bytes, truncated sequences, and surrogate encodings, and writes the decoded scalar value.

Source: `hot/lexer/interner.cpp`. Domain: `LEXER`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

measures one UTF-8 sequence at an offset, rejecting overlong leads, stray continuation bytes, truncated sequences, and surrogate encodings, and writes the decoded scalar value.

identifiers must stop at non-ASCII bytes with a lex_unicode_identifier diagnostic (LEX-002) while strings copy multibyte text verbatim, and both need the same strict sequence width.

**Inputs and outputs.** The contract comes from the source comment block of
`hot/lexer/interner.cpp`. On failure it does the following,
without any silent fallback: returns a width of zero for a malformed or truncated sequence; the caller consumes one byte and emits its own diagnostic, so scanning always advances.

**Preconditions.** offset may equal size; data and size describe the whole source; source is UTF-8 per the lexer contract.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** O(1), bounded by a four-byte sequence.

**Failure paths.** returns a width of zero for a malformed or truncated sequence; the caller consumes one byte and emits its own diagnostic, so scanning always advances.

**Evidence.** LEX-002 plus the UTF-8 string and char cases of tests/unit/lexer/lexer_test.cpp.

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** returns a width of zero for a malformed or truncated sequence; the caller consumes one byte and emits its own diagnostic, so scanning always advances. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   returns a width of zero for a malformed or truncated sequence; the caller consumes one byte and emits its own diagnostic, so scanning always advances.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: offset may equal size; data and size describe the whole source; source is UTF-8 per the lexer contract.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: offset may equal size; data and size describe the whole source; source is UTF-8 per the lexer contract.

