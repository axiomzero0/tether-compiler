# Borrow Checker

## Abstract

The borrow checker verifies ownership, borrowing, initialization, and
destruction for every function body of a checked program. Its input is the
`CheckedProgram` produced by the type checker; its output is a pass or a set
of borrow diagnostics on the shared diagnostic sink, plus a borrow model that
records move state, loans, and destruction obligations.

## Formal Definitions

```rust
struct Slot {
    name_id: u32,
    shape: i32,        // index into the shape store, or kNoShape (-1)
    root_place: u32,
    is_mut: bool,
    is_handle: bool,
    range: SourceRange,
}

enum OwnerState { kStUninit, kStInit, kStMoved, kStDestroyed, kStMaybe* }

struct Loan {
    target: u32,      // borrowed place id
    owner: u32,       // lending slot id
    exclusive: bool,
    live: bool,
}
```

- `Slot::name_id` ranges over interned identifier ids; `Slot::shape` indexes
  the shape store built from declaration types (`kNoShape` for unsourced
  shapes such as self receivers before the impl target resolves).
- `OwnerState` is the move-state lattice: `kStUninit` before any store, `kStInit`
  while usable, `Moved` after an owned transfer, `Suspended` while a live loan
  covers the place.
- `Loan::exclusive` is true for mutable borrows; shared loans may overlap each
  other but never an exclusive loan.

## Algorithm

1. `collect_declarations` walks the module once, recording struct/enum
   copyability (`#[copy]` attribute), field shapes, and alias targets.
2. `visit_function` binds one `Slot` per parameter as `Init`, then walks the
   body block.
3. `walk_expr` recurses over the expression tree in evaluation order. Reads
   require `Init` (or `Suspended` under an active loan); moves set `Moved`;
   borrows install a `Loan` and suspend the owner.
4. Control-flow joins (`if`, `match`) snapshot the slot-state vector per arm
   and merge by least-upper-bound; loop bodies merge into their entry state
   with a widening-free join because 0.1 carries no loop-carried loan
   analysis beyond suspension.
5. `walk_block` exits run deferred actions in reverse registration order and
   discharge destruction obligations for non-copy owned bindings
   (`missing_destruction` otherwise).

Complexity: O(statements x loans) per function; shape construction is
O(declarations). Assumption: the type checker ran first; shapes without a
resolvable source are treated as non-copy.

## Invariants

1. Every tracked place is in exactly one `OwnerState` at any program point.
2. A read never succeeds on `Moved` (`use_after_move`) or `Uninit`
   (`use_uninitialized`).
3. An exclusive loan is the only live loan on its target
   (`borrow_conflict` otherwise).
4. A moved-from slot re-initializes only through a new store, never through a
   read path.
5. Every non-copy owned binding reaches exactly one terminal action
   (destruction, move out, or explicit `drop`); duplicates report
   `double_destruction`.
6. Deferred actions run in reverse registration order on every exit edge.

## Integration Points

- **Depends on:** `sema::TypeChecker` (`CheckedProgram`, `FunctionModel`),
  the interner for name ids, `core::DiagSink`.
- **Depended on by:** `ir::TirBuilder` (runs only on a borrow-clean program),
  the driver's `borrowcheck` stage boundary.
- Boundary signature: `[[nodiscard]] auto check(const CheckedProgram& program)
  -> bool`.

## Known Limitations

- Loan liveness is block-scoped; a loan that could escape through a returned
  reference from a nested block is rejected conservatively rather than
  proven safe.
- Loop bodies join slot states without fixed-point widening; a loan suspended
  before a loop and re-established inside it stays suspended after the join.
- Closure captures are validated by the type checker against explicit capture
  modes; the borrow walk treats closure bodies as read-only.
