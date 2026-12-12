// CEP:FILE: tests/unit/ir/tir_cases_loop.cpp
// CEP:WHAT: Assert-based TIR unit cases for the counted-loop family: the counted-loop shape of a for over an integer range and the continue-latch contract that keeps the counter increment on both the continue and natural back edges.
// CEP:WHY: The TIR is the frontend contract consumed by LLVM emission; loop shapes are the one construct whose mis-lowering (a continue bypassing the counter advance) hangs at runtime instead of failing a test, so both the shape and the latch edge count are pinned by named cases.
// CEP:CLASS: CC
// CEP:STATUS: complete
// CEP:FAILURE: a failed assertion aborts the binary through the standard assert path (-UNDEBUG); no silent substitutions exist.
// CEP:ASSUMES: cases compile small in-memory sources through the real Parser, TypeChecker, BorrowChecker, and TirBuilder wired exactly like the driver (the parser-owned interner resolves names for the builder); the checked and borrow stages accept every case source before lowering runs.
// CEP:COST: milliseconds per case; each case owns a fresh arena, sink, parser, and builder.
// CEP:EVIDENCE: the loop-case lines of the case table in tir_test.cpp; main() prints one pass line per case.
// CEP:ID: TEST-428

#include "tir_cases.hpp"

#include <cassert>

namespace tether::ir_test::tir {

// Fixture indexes and constants of the counted-loop case.
constexpr std::uint32_t kSumFunctionIndex = 0U;
constexpr std::uint32_t kOneLoopTest = 1U;
constexpr std::uint32_t kOneCounterIncrement = 1U;
constexpr std::uint64_t kCounterStep = 1U;

// CEP:ID: TEST-20
// CEP:WHAT: A for loop over an integer range lowers to a counted loop: a counter cell, a cmp_lt header test against the upper bound, a pattern binding of the current index, and a wrapping counter increment on the back edge.
// CEP:WHY: The 0.1 counted-loop family needs no iterator trait (TTH-016-OQ-022); the endpoints come from the range expression and the counter advances by one per iteration.
// CEP:STATUS: complete
// CEP:FAILURE: a failed assert aborts the binary before the case's pass line prints.
// CEP:ASSUMES: exclusive range; the body reads the bound index exactly once.
// CEP:COST: one pipeline pass over one counted loop.
// CEP:EVIDENCE: the pass line "for_counted_loop" printed by this program's main.
void case_for_counted_loop() {
    Pipeline pipeline("fn sum(limit: u32) -> u32 effects { panic } {\n"
                      "    let mut total: u32 = 0_u32;\n"
                      "    for i in 0_u32..limit {\n"
                      "        total = total + i;\n"
                      "    }\n"
                      "    return total;\n"
                      "}\n");
    const ir::TirModule& module = pipeline.build();
    const ir::TirFunction& function = function_at(module, kSumFunctionIndex);
    // The header compares the loaded counter against the upper bound.
    std::uint32_t lt_sites = 0U;
    const ir::TirInstruction* upper = nullptr;
    for (std::uint32_t block = 0U; block < function.block_count; block += 1U) {
        for (std::uint32_t index = 0U; index < function.blocks[block]->instruction_count; index += 1U) {
            const ir::TirInstruction& instruction = instruction_at(function, block, index);
            if (instruction.opcode == ir::TirOpcode::cmp_lt
                && instruction.result.type.kind == sema::TypeKind::bool_) {
                lt_sites += 1U;
                upper = &instruction;
            }
        }
    }
    assert(lt_sites == kOneLoopTest);
    assert(upper != nullptr && upper->lhs.id != 0U && upper->rhs.id != 0U);
    // The back edge increments the counter by exactly one: the one wrapping_add
    // site must read a const_int step constant of value one as its right operand.
    // (find_const_int cannot be used here: the panic epilogue also interns a
    // one-valued constant, so the step matches by operand reachability instead.)
    std::uint32_t step_sites = 0U;
    for (std::uint32_t block = 0U; block < function.block_count; block += 1U) {
        for (std::uint32_t index = 0U; index < function.blocks[block]->instruction_count; index += 1U) {
            const ir::TirInstruction& instruction = instruction_at(function, block, index);
            if (instruction.opcode != ir::TirOpcode::wrapping_add) {
                continue;
            }
            for (std::uint32_t other = 0U; other < function.block_count; other += 1U) {
                for (std::uint32_t slot = 0U; slot < function.blocks[other]->instruction_count; slot += 1U) {
                    const ir::TirInstruction& candidate = instruction_at(function, other, slot);
                    if (candidate.opcode == ir::TirOpcode::const_int
                        && candidate.const_bits == kCounterStep
                        && candidate.result.id == instruction.rhs.id) {
                        step_sites += 1U;
                    }
                }
            }
        }
    }
    assert(step_sites == kOneCounterIncrement);
}

// Fixture indexes and constants of the continue-latch case.
constexpr std::uint32_t kLatchIncrementCount = 1U;
constexpr std::uint32_t kTwoLatchEdges = 2U;
constexpr std::uint32_t kHeaderBoundTestSlot = 1U;

// CEP:ID: TEST-21
// CEP:WHAT: A for loop containing continue lowers the continue jump into the latch block that holds the counter increment, so the increment runs on BOTH the continue and natural paths, and the header block holds the bound test.
// CEP:WHY: A continue that jumps straight to the header skips the counter advance and loops forever; the latch must be the single block that advances the counter, and both the continue edge and the natural back edge must land in it.
// CEP:STATUS: complete
// CEP:FAILURE: a failed assert aborts the binary before the case's pass line prints.
// CEP:ASSUMES: exclusive range; the body's continue is the only continue site; the latch is identified as the one block holding the wrapping_add increment.
// CEP:COST: one pipeline pass over one counted loop with a continue.
// CEP:EVIDENCE: the pass line "for_continue_latch" printed by this program's main.
void case_for_continue_latch() {
    Pipeline pipeline("fn sum(limit: u32) -> u32 effects { panic } {\n"
                      "    let mut total: u32 = 0_u32;\n"
                      "    for i in 0_u32..limit {\n"
                      "        if (i == 0_u32) {\n"
                      "            continue;\n"
                      "        }\n"
                      "        total = total + i;\n"
                      "    }\n"
                      "    return total;\n"
                      "}\n");
    const ir::TirModule& module = pipeline.build();
    const ir::TirFunction& function = function_at(module, kSumFunctionIndex);

    // The latch is the one block holding the counter increment: exactly one
    // wrapping_add site exists in this function and it lives in the latch.
    std::uint32_t latch_block = function.block_count;
    const ir::TirInstruction* increment = nullptr;
    std::uint32_t increments = 0U;
    for (std::uint32_t block = 0U; block < function.block_count; block += 1U) {
        for (std::uint32_t index = 0U; index < function.blocks[block]->instruction_count; index += 1U) {
            const ir::TirInstruction& instruction = instruction_at(function, block, index);
            if (instruction.opcode == ir::TirOpcode::wrapping_add) {
                increments += 1U;
                latch_block = block;
                increment = &instruction;
            }
        }
    }
    assert(increments == kLatchIncrementCount);
    assert(increment != nullptr);
    assert(increment->result.type.kind == sema::TypeKind::u32);
    assert(latch_block < function.block_count);

    // The latch stores the incremented counter back into the cell and ends
    // in a branch: the counter advance lives ONLY in this block.
    bool latch_stores_increment = false;
    for (std::uint32_t index = 0U; index < function.blocks[latch_block]->instruction_count; index += 1U) {
        const ir::TirInstruction& instruction = instruction_at(function, latch_block, index);
        if (instruction.opcode == ir::TirOpcode::store
            && instruction.rhs.id == increment->result.id) {
            latch_stores_increment = true;
        }
    }
    assert(latch_stores_increment);
    const ir::TirInstruction& latch_tail = last_instruction(function, latch_block);
    assert(latch_tail.opcode == ir::TirOpcode::branch);

    // BOTH the continue jump and the natural body-end edge target the latch:
    // two distinct predecessor blocks end in a branch to the latch, so the
    // increment runs on the continue path and on the natural path.
    std::uint32_t latch_edges = 0U;
    for (std::uint32_t block = 0U; block < function.block_count; block += 1U) {
        const ir::TirInstruction& tail = last_instruction(function, block);
        if (tail.opcode == ir::TirOpcode::branch && tail.target_block == latch_block) {
            latch_edges += 1U;
        }
        if (tail.opcode == ir::TirOpcode::cond_branch
            && (tail.target_block == latch_block || tail.rhs.id == latch_block)) {
            latch_edges += 1U;
        }
    }
    assert(latch_edges == kTwoLatchEdges);

    // The latch branches back to the header, whose block opens with the
    // counter load and holds the bound test before its conditional branch.
    const std::uint32_t header_block = latch_tail.target_block;
    const ir::TirInstruction& counter_load = instruction_at(function, header_block, 0U);
    assert(counter_load.opcode == ir::TirOpcode::load);
    const ir::TirInstruction& bound_test = instruction_at(function, header_block, kHeaderBoundTestSlot);
    assert(bound_test.opcode == ir::TirOpcode::cmp_lt);
    assert(bound_test.lhs.id == counter_load.result.id);
    assert(bound_test.result.type.kind == sema::TypeKind::bool_);
    const ir::TirInstruction& header_tail = last_instruction(function, header_block);
    assert(header_tail.opcode == ir::TirOpcode::cond_branch);
    assert(header_tail.lhs.id == bound_test.result.id);
    assert(header_tail.target_block != header_tail.rhs.id);
}

} // namespace tether::ir_test::tir
