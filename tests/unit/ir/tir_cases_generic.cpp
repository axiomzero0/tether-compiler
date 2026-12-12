// CEP:FILE: tests/unit/ir/tir_cases_generic.cpp
// CEP:WHAT: Assert-based TIR unit cases for monomorphization: call-site specialization with (original, args) dedup, exclusion of uninstantiated generic originals from the module, and nested generic specialization through the mint worklist.
// CEP:WHY: TTH-014 section 9.6 makes monomorphization the generic implementation strategy: every generic function enters the module only as concrete call-site specializations with static dispatch; the instance shape (substituted param and return types, minted module slot) must be pinned by named cases.
// CEP:CLASS: CC
// CEP:STATUS: complete
// CEP:FAILURE: a failed assertion aborts the binary through the standard assert path (-UNDEBUG); no silent substitutions exist.
// CEP:ASSUMES: cases compile small in-memory sources through the real Parser, TypeChecker, BorrowChecker, and TirBuilder wired exactly like the driver (the parser-owned interner resolves names for the builder); sema validates explicit generic arguments at every call and the borrow checker accepts the bodies.
// CEP:COST: milliseconds per case; each case owns a fresh arena, sink, parser, and builder.
// CEP:EVIDENCE: the generic-case lines of the case table in tir_test.cpp; main() prints one pass line per case.
// CEP:ID: TEST-429

#include "tir_cases.hpp"

#include <cassert>

namespace tether::ir_test::tir {

// Fixture constants of the monomorphization cases: one instance of a
// one-parameter generic at a u32 call site, one module slot for the caller,
// and one call argument.
constexpr std::uint32_t kGenericModuleCount = 2U;
constexpr std::uint32_t kMainFunctionIndex = 0U;
constexpr std::uint32_t kIdInstanceIndex = 1U;
constexpr std::uint32_t kOneCallArgument = 1U;
constexpr std::uint32_t kNestedModuleCount = 3U;
constexpr std::uint32_t kOuterInstanceIndex = 1U;
constexpr std::uint32_t kInnerInstanceIndex = 2U;

// CEP:ID: TEST-22
// CEP:WHAT: A generic call site specializes: the module carries exactly the caller and one id<u32> instance, the instance is marked is_instance with u32 param and return types, and the caller's call_direct binds to the instance's minted module slot.
// CEP:WHY: Aggressive monomorphization (TTH-014 section 9.6) puts only concrete specializations in the module; the call must reach the instance, never the uninstantiated original.
// CEP:STATUS: complete
// CEP:FAILURE: a failed assert aborts the binary before the case's pass line prints.
// CEP:ASSUMES: sema validated the explicit u32 argument; the id function's generic original never enters the module.
// CEP:COST: one pipeline pass over one generic call.
// CEP:EVIDENCE: the pass line "generic_specializes_instance" printed by this program's main.
void case_generic_specializes_instance() {
    Pipeline pipeline("fn id<T>(x: T) -> T effects { panic } {\n"
                      "    return x;\n"
                      "}\n"
                      "\n"
                      "fn main() -> u32 effects { panic } {\n"
                      "    return id::<u32>(5_u32);\n"
                      "}\n");
    const ir::TirModule& module = pipeline.build();
    assert(module.function_count == kGenericModuleCount);
    const ir::TirFunction& caller = function_at(module, kMainFunctionIndex);
    const ir::TirFunction& instance = function_at(module, kIdInstanceIndex);
    assert(!caller.is_instance);
    assert(instance.is_instance);
    assert(instance.instance_arg_count == 1U);
    assert(instance.instance_args != nullptr);
    assert(instance.instance_args[0].kind == sema::TypeKind::u32);
    assert(instance.return_type.kind == sema::TypeKind::u32);
    assert(instance.param_count == 1U);
    assert(instance.params[0] != nullptr);
    assert(instance.params[0]->value.type.kind == sema::TypeKind::u32);

    // The caller's call_direct targets the instance's module slot with the
    // constant argument.
    const ir::TirInstruction* call = nullptr;
    for (std::uint32_t block = 0U; block < caller.block_count && call == nullptr; block += 1U) {
        for (std::uint32_t index = 0U; index < caller.blocks[block]->instruction_count; index += 1U) {
            const ir::TirInstruction& instruction = instruction_at(caller, block, index);
            if (instruction.opcode == ir::TirOpcode::call_direct) {
                call = &instruction;
                break;
            }
        }
    }
    assert(call != nullptr);
    assert(call->callee_id == kIdInstanceIndex);
    assert(call->arg_count == kOneCallArgument);
    assert(call->result.type.kind == sema::TypeKind::u32);
}

// CEP:ID: TEST-23
// CEP:WHAT: Two call sites naming the same generic arguments share one instance (dedup), and an uninstantiated generic original is absent from the module entirely.
// CEP:WHY: The instance key is (original, resolved arguments): dedup shares one specialized body between all sites naming the same types, and an original with no call site has no module presence (TTH-014 section 9.6).
// CEP:STATUS: complete
// CEP:FAILURE: a failed assert aborts the binary before the case's pass line prints.
// CEP:ASSUMES: sema validated both explicit argument lists; the pick function is never called, so it must not specialize.
// CEP:COST: one pipeline pass over two generic call sites.
// CEP:EVIDENCE: the pass line "generic_dedup_and_exclusion" printed by this program's main.
void case_generic_dedup_and_exclusion() {
    Pipeline pipeline("fn id<T>(x: T) -> T effects { panic } {\n"
                      "    return x;\n"
                      "}\n"
                      "\n"
                      "fn pick<U>(a: U) -> U effects { panic } {\n"
                      "    return a;\n"
                      "}\n"
                      "\n"
                      "fn main() -> u32 effects { panic } {\n"
                      "    let a: u32 = id::<u32>(5_u32);\n"
                      "    let b: u32 = id::<u32>(6_u32);\n"
                      "    return a + b;\n"
                      "}\n");
    const ir::TirModule& module = pipeline.build();
    // main plus exactly ONE id<u32> instance; pick<U> was never called, so
    // neither its original nor any instance appears.
    assert(module.function_count == kGenericModuleCount);
    std::uint32_t instances = 0U;
    for (std::uint32_t index = 0U; index < module.function_count; index += 1U) {
        const ir::TirFunction& function = function_at(module, index);
        if (function.is_instance) {
            instances += 1U;
        }
    }
    assert(instances == 1U);
    const ir::TirFunction& instance = function_at(module, kIdInstanceIndex);
    assert(instance.is_instance);
    assert(instance.instance_args != nullptr);
    assert(instance.instance_args[0].kind == sema::TypeKind::u32);
}

// CEP:ID: TEST-24
// CEP:WHAT: A generic function whose body calls another generic function specializes transitively: the outer instance's body lowers under its bindings and the inner call mints its own instance in the same module.
// CEP:WHY: The worklist must drain minted instances deterministically; nested generic calls inside a specialized body must resolve their arguments under the ENCLOSING bindings, not the original's parameter names.
// CEP:STATUS: complete
// CEP:FAILURE: a failed assert aborts the binary before the case's pass line prints.
// CEP:ASSUMES: sema validated both explicit argument lists; the outer call names u32 so the nested id<u32> instance must exist beside the outer<u32> instance.
// CEP:COST: one pipeline pass over a nested generic call chain.
// CEP:EVIDENCE: the pass line "generic_nested_specialization" printed by this program's main.
void case_generic_nested_specialization() {
    Pipeline pipeline("fn id<T>(x: T) -> T effects { panic } {\n"
                      "    return x;\n"
                      "}\n"
                      "\n"
                      "fn wrap<W>(x: W) -> W effects { panic } {\n"
                      "    return id::<W>(x);\n"
                      "}\n"
                      "\n"
                      "fn main() -> u32 effects { panic } {\n"
                      "    return wrap::<u32>(7_u32);\n"
                      "}\n");
    const ir::TirModule& module = pipeline.build();
    // main + wrap<u32> instance + id<u32> instance.
    assert(module.function_count == kNestedModuleCount);
    const ir::TirFunction& outer = function_at(module, kOuterInstanceIndex);
    assert(outer.is_instance);
    assert(outer.instance_args != nullptr);
    assert(outer.instance_args[0].kind == sema::TypeKind::u32);
    // The outer instance's call binds to the inner instance's slot.
    const ir::TirInstruction* call = nullptr;
    for (std::uint32_t block = 0U; block < outer.block_count && call == nullptr; block += 1U) {
        for (std::uint32_t index = 0U; index < outer.blocks[block]->instruction_count; index += 1U) {
            const ir::TirInstruction& instruction = instruction_at(outer, block, index);
            if (instruction.opcode == ir::TirOpcode::call_direct) {
                call = &instruction;
                break;
            }
        }
    }
    assert(call != nullptr);
    assert(call->callee_id == kInnerInstanceIndex);
    const ir::TirFunction& inner = function_at(module, kInnerInstanceIndex);
    assert(inner.is_instance);
    assert(inner.instance_args != nullptr);
    assert(inner.instance_args[0].kind == sema::TypeKind::u32);
}

} // namespace tether::ir_test::tir
