# Threat Model

**System:** the Tether compiler, `tetherc`, converting `.tth` source files
into checked LLVM 23.1 IR and native objects.

## 1. Assets

1. **Correctness of the produced artifact.** The IR and objects must
   implement the source's checked semantics; a miscompile is the highest-value
   compromise because it is silent downstream.
2. **Diagnostic integrity.** Every rejected program must fail with a named
   diagnostic; an attacker must not be able to trade a rejection for a
   downgrade to success.
3. **Build host integrity.** The compiler runs on the developer's machine and
   writes the files the invocation names; it must not read or write outside
   its declared outputs.
4. **Supply chain.** The pinned toolchain (C++26, LLVM 23.1.x) and the
   repository's own sources are the only trusted inputs to a build.

## 2. Trust boundaries

| Boundary | Trusted side | Untrusted side | Crossing control |
| --- | --- | --- | --- |
| Source input | compiler stages | `.tth` bytes | lexer/parser validate and bound every construct; the arena caps total allocation |
| Diagnostics sink | stage logic | sink consumers | bounded record storage (`kMaxStoredDiagnostics`) |
| CLI arguments | driver logic | environment strings | options are parsed into a value type; unknown flags are usage errors, never best-effort guesses |
| Files written | driver output stage | filesystem | outputs open only the paths the user named; obligations artifacts stay under the requested root |
| Verification verdicts (Profile C) | verdict gate | verdict files the user supplies | every line must name a known obligation; missing or unauthorized payloads fail the gate (`verify_missing_verdicts`, `verify_unauthorized_assumption`) |
| Emitted IR | LLVM pipeline | TIR contract | `llvm::verifyModule` gates emission; a failed verification is a diagnostic, not a warning |

## 3. Attack surfaces and mitigations

1. **Malformed sources** (the primary surface). Byte-probing inputs reach the
   lexer first: identifiers are ASCII-only, string and comment nesting are
   bounded, integers carry mandatory suffixes, and every limit is a named
   constant with a capacity diagnostic (`driver_capacity_exceeded`). The parser
   bounds recursion (`k_max_parse_depth`) and produces error nodes instead of
   fabricating valid trees; sema then borrow checking run with hard error
   counts that block lowering. A program that reaches codegen has passed every
   named gate.
2. **Arena exhaustion.** All stage allocations come from one bump arena sized
   from the input; exhaustion is a capacity exit, never an unchecked `new`.
   The arena is freed once at pipeline exit, so no lifetime confusion escapes
   a stage.
3. **Diagnostic flooding.** The sink counts everything it is told but retains
   a bounded window; a flood cannot exhaust memory and cannot turn the exit
   code into success.
4. **Contract and verdict forgery** (Profile C). Verdict files name
   obligations by id; unknown ids, unproven obligations, and requires payloads
   that were never authorized are hard failures. The gate trusts only what the
   obligations manifest of the same run emitted.
5. **Extern declarations.** `extern "C"` names cross into the linker's
   namespace; the ABI layout checks (`typecheck_decl`) reject oversized or
   mismatched parameter layouts before emission, so an extern cannot smuggle
   an unchecked shape into the artifact.
6. **Unsafe blocks.** Unsafe authority is explicit (`unsafe(authority)`),
   authority bits are a closed vocabulary, and `unsafe_outside_block` /
   `unsafe_wrong_authority` reject every other use. The unsafe audit
   (see `unsafe-audit.md`) is the inventory of what unsafe code may do in 0.1.

## 4. Non-goals

- The compiler is not hardened against a hostile *build environment* (compromised
  LLVM, hostile CMake toolchain); the pinned toolchain is trusted by design.
- Denial of service through pathological *compilation time* is bounded by the
  named limits but not by wall-clock quotas.
- The produced artifact's own runtime behavior is the source program's
  responsibility; the compiler guarantees the checked semantics of what was
  written, not the intent of what was written.
