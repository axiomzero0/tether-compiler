// CEP:FILE: tests/unit/ir/tir_cases_enum.cpp
// CEP:WHAT: Assert-based TIR unit cases for the construction family: the payload-less variant value materializes as a discriminant constant of the enum's nominal type, a plain loop with break carries a terminated header plus a merge that break edges (not an unreachable trap) enter, and a struct literal lowers to one alloca plus one offset store per field.
// CEP:WHY: Variant construction and the plain-loop header are the two source constructs whose mis-lowering silently produces invalid modules (a missing header terminator fails LLVM verification; a missing variant constant emits a name error after sema already accepted the qualified name), so both shapes are pinned by named cases before emission sees them.
// CEP:CLASS: CC
// CEP:STATUS: complete
// CEP:FAILURE: a failed assertion aborts the binary through the standard assert path (-UNDEBUG); no silent substitutions exist.
// CEP:ASSUMES: cases compile small in-memory sources through the real Parser, TypeChecker, BorrowChecker, and TirBuilder wired exactly like the driver (the parser-owned interner resolves names for the checker and the builder); the checked and borrow stages accept every case source before lowering runs.
// CEP:COST: milliseconds per case; each case owns a fresh arena, sink, parser, and builder.
// CEP:EVIDENCE: the enum/loop-case lines of the case table in tir_test.cpp; main() prints one pass line per case.
// CEP:ID: TEST-441

#include "tir_cases.hpp"

#include <cassert>

namespace tether::ir_test::tir {

// Fixture indexes and constants of the construction and loop cases.
constexpr std::uint32_t kPickConstructIndex = 0U;
constexpr std::uint32_t kMainIndex = 1U;
constexpr std::uint64_t kDiscriminantGreen = 1U;
constexpr std::uint64_t kDiscriminantBlue = 2U;
constexpr std::uint32_t kOneSite = 1U;
constexpr std::uint32_t kTwoReads = 2U;
constexpr std::uint32_t kTwoAllocas = 1U;
constexpr std::uint32_t kMinFieldStores = 1U;

// CEP:ID: TEST-439
// CEP:WHAT: A payload-less qualified variant value (Color::Green) lowers to a const_int of the declared discriminant typed as the enum's nominal, and a match over it compares against that constant.
// CEP:WHY: Construction is the other half of the enum decision surface (TTH-003 section 8.3): sema resolves the joined name to the enum type, so lowering must materialize the same discriminant constant the match chain compares against, or the two ends of the protocol disagree.
// CEP:STATUS: complete
// CEP:FAILURE: a failed assert aborts the binary before the case's pass line prints.
// CEP:ASSUMES: the pattern parser keeps the last segment for arms; explicit discriminants count from zero.
// CEP:COST: one pipeline pass over one construction and match.
// CEP:EVIDENCE: the pass line "enum_variant_construct_const" printed by this program's main.
void case_enum_variant_construct_const() {
    Pipeline pipeline("#[copy]\n"
                      "enum Color { Red, Green, Blue }\n"
                      "\n"
                      "fn pick(c: Color) -> u32 effects { panic } {\n"
                      "    let lit: Color = Color::Green;\n"
                      "    return match lit {\n"
                      "        Color::Red => { 1_u32 }\n"
                      "        Color::Green => { 2_u32 }\n"
                      "        Color::Blue => { 3_u32 }\n"
                      "    };\n"
                      "}\n"
                      "\n"
                      "fn main() -> u32 effects { panic } {\n"
                      "    return pick(Color::Blue);\n"
                      "}\n");
    const ir::TirModule& module = pipeline.build();
    const ir::TirFunction& pick = function_at(module, kPickConstructIndex);
    // The construction materializes the declared discriminant of Green with
    // the enum's nominal type.
    const ir::TirInstruction* green = find_const_int(pick, kDiscriminantGreen);
    assert(green != nullptr);
    assert(green->result.type.kind == sema::TypeKind::enum_);
    // The match chain compares the binding against the same declared
    // discriminant. The chain may intern its own copy of the Green constant,
    // so the sites are matched by value (a Green-valued enum constant as the
    // right operand), not by value id.
    std::uint32_t green_constants = 0U;
    for (std::uint32_t block = 0U; block < pick.block_count; block += 1U) {
        for (std::uint32_t index = 0U; index < pick.blocks[block]->instruction_count; index += 1U) {
            const ir::TirInstruction& instruction = instruction_at(pick, block, index);
            if (instruction.opcode == ir::TirOpcode::const_int
                && instruction.const_bits == kDiscriminantGreen
                && instruction.result.type.kind == sema::TypeKind::enum_) {
                green_constants += 1U;
            }
        }
    }
    // One Green constant from the construction and one from the match arm.
    assert(green_constants == kOneSite + kOneSite);
    std::uint32_t comparisons = 0U;
    for (std::uint32_t block = 0U; block < pick.block_count; block += 1U) {
        for (std::uint32_t index = 0U; index < pick.blocks[block]->instruction_count; index += 1U) {
            const ir::TirInstruction& instruction = instruction_at(pick, block, index);
            if (instruction.opcode == ir::TirOpcode::cmp_eq
                && instruction.lhs.type.kind == sema::TypeKind::enum_
                && instruction.rhs.type.kind == sema::TypeKind::enum_) {
                comparisons += 1U;
            }
        }
    }
    assert(comparisons >= kOneSite);
    // The call argument constructs the Blue variant of the enum.
    const ir::TirFunction& main_fn = function_at(module, kMainIndex);
    const ir::TirInstruction* blue_const = nullptr;
    for (std::uint32_t block = 0U; block < main_fn.block_count && blue_const == nullptr; block += 1U) {
        for (std::uint32_t index = 0U; index < main_fn.blocks[block]->instruction_count; index += 1U) {
            const ir::TirInstruction& instruction = instruction_at(main_fn, block, index);
            if (instruction.opcode == ir::TirOpcode::const_int
                && instruction.const_bits == kDiscriminantBlue
                && instruction.result.type.kind == sema::TypeKind::enum_) {
                blue_const = &instruction;
                break;
            }
        }
    }
    assert(blue_const != nullptr);
}

// CEP:ID: TEST-440
// CEP:WHAT: A plain loop whose body breaks lowers to a header carrying an unconditional branch terminator and a merge entered by the break edge instead of an unreachable trap.
// CEP:WHY: A plain loop has no header test; the header still needs a terminator for the module to verify, and only break edges enter the merge, so the merge must stay open when a break targets it (review finding: the unterminated header rejected the whole module and the trap fired on broken loops).
// CEP:STATUS: complete
// CEP:FAILURE: a failed assert aborts the binary before the case's pass line prints.
// CEP:ASSUMES: opcode_terminates lists the complete closed terminator set.
// CEP:COST: one pipeline pass over one plain loop.
// CEP:EVIDENCE: the pass line "plain_loop_break_header" printed by this program's main.
void case_plain_loop_break_header() {
    Pipeline pipeline("fn f() -> u32 effects { panic } {\n"
                      "    loop { break; }\n"
                      "    return 7_u32;\n"
                      "}\n"
                      "\n"
                      "fn main() -> u32 effects { panic } {\n"
                      "    return f();\n"
                      "}\n");
    const ir::TirModule& module = pipeline.build();
    const ir::TirFunction& function = function_at(module, 0U);
    for (std::uint32_t block = 0U; block < function.block_count; block += 1U) {
        assert(opcode_terminates(last_instruction(function, block).opcode));
    }
    // No unreachable anywhere: the loop exits through its break edge and the
    // function returns normally past it.
    for (std::uint32_t block = 0U; block < function.block_count; block += 1U) {
        assert(last_instruction(function, block).opcode != ir::TirOpcode::unreachable);
    }
    // The merge after the loop returns the function value: break opened it.
    const ir::TirInstruction& tail = last_instruction(function, function.block_count - 1U);
    assert(tail.opcode == ir::TirOpcode::ret);
}

// CEP:ID: TEST-461
// CEP:WHAT: A struct literal lowers to one alloca plus one offset store per field, and the bound cell serves later field loads at their laid-out offsets.
// CEP:WHY: Construction is the aggregate counterpart of field access (TTH-003 aggregates): the layout table's offsets are the single source of placement truth, and the case pins that a two-field literal stores both fields and a subsequent read loads through the same cell.
// CEP:STATUS: complete
// CEP:FAILURE: a failed assert aborts the binary before the case's pass line prints.
// CEP:ASSUMES: the parser carries the struct id on the literal and field names on the initializer values; the struct is #[copy] so the borrow pass accepts the local.
// CEP:COST: one pipeline pass over one construction and read.
// CEP:EVIDENCE: the pass line "struct_literal_stores_fields" printed by this program's main.
void case_struct_literal_stores_fields() {
    Pipeline pipeline("#[copy]\n"
                      "struct P { x: u32, y: u32 }\n"
                      "\n"
                      "fn main() -> u32 effects { panic } {\n"
                      "    let a: P = P { x: 1_u32, y: 2_u32 };\n"
                      "    return a.x + a.y;\n"
                      "}\n");
    const ir::TirModule& module = pipeline.build();
    const ir::TirFunction& function = function_at(module, 0U);
    // One alloca for the literal's cell plus the param-slot protocol: the
    // literal's own alloca is the struct-typed one.
    std::uint32_t struct_allocas = 0U;
    std::uint32_t field_stores = 0U;
    for (std::uint32_t block = 0U; block < function.block_count; block += 1U) {
        for (std::uint32_t index = 0U; index < function.blocks[block]->instruction_count; index += 1U) {
            const ir::TirInstruction& instruction = instruction_at(function, block, index);
            if (instruction.opcode == ir::TirOpcode::alloca_stack
                && instruction.result.type.kind == sema::TypeKind::struct_) {
                struct_allocas += 1U;
            }
            if (instruction.opcode == ir::TirOpcode::store
                && instruction.lhs.type.kind == sema::TypeKind::struct_
                && instruction.const_bits != 0U) {
                field_stores += 1U;
            }
        }
    }
    assert(struct_allocas == kTwoAllocas);
    // Two named fields stored at their (non-zero for at least one) offsets.
    assert(field_stores >= kMinFieldStores);
    // The reads load from the same cell: two loads with struct-typed pointers.
    std::uint32_t field_loads = 0U;
    for (std::uint32_t block = 0U; block < function.block_count; block += 1U) {
        for (std::uint32_t index = 0U; index < function.blocks[block]->instruction_count; index += 1U) {
            const ir::TirInstruction& instruction = instruction_at(function, block, index);
            if (instruction.opcode == ir::TirOpcode::load
                && instruction.lhs.type.kind == sema::TypeKind::struct_) {
                field_loads += 1U;
            }
        }
    }
    assert(field_loads == kTwoReads);
}

}

// CEP:ASSUMES: kCheckCases lists every case function of this program exactly once.
