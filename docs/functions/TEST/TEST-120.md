# TEST-120

proves the unit order rules: a second module declaration, a module or import after items, and the import wildcard are named rejections, and late import recovery never reaches the header arrays.

Source: `tests/unit/parser/parser_module_test.cpp`. Domain: `TEST`.
Curated: no — this page is derived mechanically from the source contract
(the CEP block); it carries no hand-authored silicon analysis.

## Tier 1: Beginner

proves the unit order rules: a second module declaration, a module or import after items, and the import wildcard are named rejections, and late import recovery never reaches the header arrays.

the compilation-unit grammar fixes [module_declaration], { import_declaration }, { top_level_declaration }; late or repeated header forms must be rejected by name.

**Inputs and outputs.** The contract comes from the source comment block of
`tests/unit/parser/parser_module_test.cpp`. On failure it does the following,
without any silent fallback: any late or repeated header form parsing cleanly, or a recovered import reaching the imports array, aborts via assert.

**Preconditions.** rejection rows assert exact diagnostic identity and count.

**Postconditions.** The function either completes its documented effect or
reports the failure above; it never degrades quietly.


## Tier 2: Silicon Reality

**Cost model.** six small-fixture parses.

**Failure paths.** any late or repeated header form parsing cleanly, or a recovered import reaching the imports array, aborts via assert.

**Evidence.** the assertions below; listed in kModuleCases and run by main().

**Microarchitectural notes.** This page records what the source contract
declares. Cycle-level measurements (execution-port utilization, cache-line
effects, exact instruction sequences) are NOT recorded for the 0.1 compiler
pipeline: no cycle-accurate model of this code exists, and the CEP&CC
integrity rules forbid inventing one. Treat the cost line above as the
declared complexity budget, not as measured silicon numbers.


## Silent Failure Checklist

1. **Fallbacks.** any late or repeated header form parsing cleanly, or a recovered import reaching the imports array, aborts via assert. The source declares no telemetry counters for
   the 0.1 pipeline; failures are counted diagnostics, and any path that
   would substitute a partial result is a defect under the fallback ban.
2. **Truncation.** Narrowing conversions would have to appear in the
   FAILURE line above to be part of the contract; the source declares:
   any late or repeated header form parsing cleanly, or a recovered import reaching the imports array, aborts via assert.
3. **Wrapping.** Overflow-capable arithmetic lowers through the checked
   operators that trap through `tether_panic` when the 0.1 pipeline
   produces it; the source's own assumption record is: rejection rows assert exact diagnostic identity and count.
4. **Error codes.** Every fallible operation this function performs is
   checked against its documented failure contract above; the source
   declares these assumptions: rejection rows assert exact diagnostic identity and count.

