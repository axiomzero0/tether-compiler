# Unsafe-Code Audit (Tether 0.1, TTH-010)

**Scope:** every construct that leaves the safe subset inside the compiler's
own surface and inside the language it accepts.

## 1. Unsafe surface of the language (accepted by the frontend)

| Construct | Authority required | Gate diagnostic | 0.1 coverage |
| --- | --- | --- | --- |
| Raw-pointer dereference `*p` | `unsafe(memory)` | `unsafe_outside_block` (8001) outside an unsafe block; `unsafe_wrong_authority` (8003) with a mismatched authority | lowered through TIR load/store with pointer values |
| Address-of `&x` | none (place form) | `lower_unsupported_construct` (9001) on non-cell places | safe: only cell-backed locals are addressable |
| `extern "C"` declarations | effects clause mandatory | `effect_missing` (6001) without effects; ABI layout checks reject oversized shapes | emitted as ABI symbols |
| `unsafe fn` declarations | unsafe contract mandatory | `unsafe_missing_contract` (8002) | body checked under the declared authority mask |
| Volatile loads/stores, atomics | `unsafe(memory)` / effects bits | `unsafe_outside_block`, effect gates | lowered through dedicated TIR opcodes |

**Finding L-1.** Authority is a closed five-bit vocabulary (bare unsafe plus
memory/hardware/privileged); no authority bypass exists in 0.1 because the
parser rejects the reserved `typeof`/`var` spellings that would let a program
name types the checker never saw (`parse_reserved_construct`).

**Finding L-2.** Unsafe blocks scope: the authority mask restores on block
exit (`typecheck_expr`, expr_unsafe case), so authority cannot leak into
enclosing code. The borrow checker still runs over unsafe bodies; unsafe
grants effect authority, not ownership escape.

**Finding L-3.** Known open edge: `addr_of` on an immutable (direct) binding
gates with `lower_unsupported_construct` rather than accepting the address;
there is no unsafe path that produces a dangling reference from a direct value.

## 2. Unsafe surface of the compiler implementation

| Site | Kind | Control |
| --- | --- | --- |
| `reinterpret_cast`-free arena storage (`BumpArena`) | raw storage as `std::byte` | alignment is passed at every allocation; arena math is size-checked, exhaustion is a capacity diagnostic |
| Interned string views | raw pointers into arena storage | the interner outlives every view; views are never freed separately |
| Lexer cursor arithmetic | pointer walk over the source view | the view length caps every advance; no branch reads past `size` without a bounds check first |
| LLVM emission | `llvm::Function::Create` with interned symbol text | `verifyModule` gates the module; symbol collisions from same-named methods are table-indexed, never name-resolved |
| Driver file I/O | `fopen`/`fwrite` on user-named paths | only `-o`, obligations, and verdict paths are written; failures are `io_error` exits |

**Finding C-1.** No `static_assert`-disabled cast or `const_cast` exists in
`hot/`; the CEP-0 kernels allocate nothing after init by contract, and the
bench suite re-records cycle evidence when they change (`benches/RESULTS.md`).

**Finding C-2.** The verify engine's SMT emission writes only under the
requested obligations root; profile C reads exactly one verdicts file. The
gate never executes solver output; it parses verdict lines as data.

## 3. Externally visible guarantees kept by this audit

1. Every unsafe construct in the language names its authority at the use site
   (TTH-001, TTH-017); the closed authority vocabulary cannot be extended
   from source text.
2. The compiler itself allocates through one arena per run; no stage performs
   unchecked arithmetic on host sizes without a bounds check first.
3. Emitted IR is verified before it is written; a failed verification is a
   diagnostic exit (9002), never a best-effort artifact.
