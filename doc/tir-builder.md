# TIR Builder

## Abstract

The TIR builder lowers a borrow-checked program's functions onto Tether IR
(TIR), the explicit value/instruction form the LLVM emitter consumes. Its
input is the `CheckedProgram`; its output is one `TirModule` of functions,
struct layouts, enum discriminant tables, and extern declarations.

## Formal Definitions

```rust
enum TirOpcode { ConstInt, ConstFloat, ConstBool, ConstChar,
                Load, Store, AllocaStack, AllocaStatic,
                Add, Sub, Mul, Div, Rem, /* checked_* and wrapping_* ... */
                CmpEq, CmpNe, CmpLt, CmpLe, CmpGt, CmpGe,
                Branch, CondBranch, Unreachable,
                CallDirect, CallIndirect, CallExtern, Ret, /* ... */ }

struct TirValue { id: u32, type: TirType }

struct TirInstruction {
    opcode: TirOpcode,
    result: TirValue, lhs: TirValue, rhs: TirValue, aux: TirValue,
    args: *mut TirValue, arg_count: u32,       // call operands, ret values
    target_block: u32,                         // branch targets
    const_bits: u64,                           // load/store offsets, const bits
    flags: u32,                                // result-cell and store flags
}

struct TirFunction {
    name_id: u32,
    params: *mut TirParam, param_count: u32,
    return_type: TirType,
    blocks: *mut TirBlock, block_count: u32,
    effects_mask: u32, is_extern: bool, is_exported: bool,
}
```

- `TirValue::id` is unique per function; block ids are dense from 0.
- `flags` carries the join protocol: an `AllocaStack` with
  `k_flag_result_cell` receives exactly one flagged store per edge into its
  merge block, and the merge block opens with the matching load so emission
  builds a phi.
- `const_bits` doubles as the byte offset for load/store and the constant bits
  for const opcodes.

## Algorithm

1. Declaration pass: collect struct layouts, enum variant discriminants, and
   the function table in declaration order (methods flagged `is_method` with
   their receiver form; externs numbered from 1).
2. Per function: bind parameters as fresh values (self receivers typed from
   the impl target of the checked model), then lower the body block.
3. Expression lowering emits value-producing instructions in evaluation
   order; control flow allocates explicit blocks (`new_block`,
   `switch_to`) and terminates each with branch/cond-branch/ret/unreachable.
4. Joins (if/match/break values) allocate one entry-hoisted cell and store
   once per predecessor edge (`store_join_value`), opening the merge block
   with the join load (`load_join_value`).
5. Checked arithmetic emits the checked opcode plus a conditional branch on
   the aux trap flag into a shared panic block that calls `tether_panic` with
   the documented reason constant, then `unreachable`.

Complexity: O(AST size) with one arena allocation per instruction; joins add
one cell per merge point. Assumption: the borrow checker accepted the body, so
every read place is initialized and every non-copy binding has a terminal
action.

## Invariants

1. Every block terminates in exactly one terminator opcode.
2. Every join has at most one flagged cell and exactly one flagged store per
   incoming edge.
3. Value ids are unique within a function and never reused across functions.
4. A call_direct callee id is a function-table index; a call_extern callee id
   is the extern table position from 1.
5. Panic epilogues are appended after body lowering and share one block per
   reason constant per function.
6. Methods resolve only through the method table; free functions only through
   the free-function name (`find_function` skips `is_method` entries).

## Integration Points

- **Depends on:** `sema::CheckedProgram`, `sema::Type` shapes,
  `core::DiagSink`, the program interner through the name-text hook.
- **Depended on by:** `codegen::LlvmEmitter` (consumes `TirModule`), the
  driver's `tir` stage boundary.
- Boundary signature: `[[nodiscard]] auto build(const sema::CheckedProgram&
  program) -> bool`.

## Known Limitations

- Payload-bearing enum variant match arms gate with
  `lower_unsupported_construct`: 0.1 TIR has no tagged-union payload layout.
- Array and slice iteration gates with `lower_unsupported_construct`: there is
  no dynamic-index opcode yet; counted loops over integer bounds lower.
- Struct and aggregate literals have no 0.1 lowering; method receivers over
  scalar targets are the exercised path.
- Generic functions lower as declared; the 0.1 model carries no instantiation
  list, so monomorphization is out of scope.
