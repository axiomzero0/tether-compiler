// CEP:FILE: cold/ir/tir_build_generic.cpp
// CEP:WHAT: Generic instantiation engine of the TIR lowering: generic-argument resolution onto concrete TIR types, instance minting with (original, args) dedup, the instantiation budget and depth guards, and the mint-time signature resolution under the instance's own bindings.
// CEP:WHY: TTH-014 section 9.6 makes monomorphization the default generic implementation strategy: every generic function enters the module only as the set of its concrete call-site specializations, statically dispatched with no generic runtime metadata; the checker validated bodies generically and rejected inference (TTH-005 TYPE-005), so lowering substitutes the explicit arguments each call already names.
// CEP:CLASS: CEP-1
// CEP:STATUS: complete
// CEP:FAILURE: arity mismatches and missing argument lists fail with type_generic_argument_required (the internal consistency path — sema rejected those programs first); budget exhaustion reports driver_capacity_exceeded once through the sink and depth overflow past core::k_max_instantiation_depth aborts the mint; both return a null callee so lowering surfaces the diagnostic.
// CEP:ASSUMES: the checked program's generic declarations passed bounds validation at every call (typecheck_call.cpp check_generic_arguments), so every reachable call site carries an explicit list whose arity equals the declaration's generic_count; resolve_type is the single type-resolution authority and consults generic_bindings for parameter names.
// CEP:COST: O(instances x table) dedup scan per mint plus O(argument types) resolution; the instantiation count is bounded by core::k_max_instantiations and the chain depth by core::k_max_instantiation_depth.
// CEP:EVIDENCE: tests/unit/ir/tir_cases_generic.cpp monomorphization cases; the generic_call_monomorphizes conformance row.

#include "tether/ir/tir.hpp"
#include "tether/sema/names.hpp"

#include "tether/core/limits.hpp"

#include <optional>
#include <utility>
#include <vector>

namespace tether::ir {

// CEP:ID: TIR-171
// CEP:WHAT: Reports whether an entry is a generic original: a declared function with generic parameters that is not itself an instance.
// CEP:WHY: Call sites resolve generic originals only through specialization; instances and plain functions bind directly (TTH-014 section 9.6).
// CEP:STATUS: complete
// CEP:FAILURE: none; a pure classifier over the entry table.
// CEP:ASSUMES: the entry table is registered; an original's decl carries its generic parameters.
// CEP:COST: O(1).
// CEP:EVIDENCE: tests/unit/ir/tir_cases_generic.cpp original-vs-instance classification.
[[nodiscard]] auto TirBuilder::FunctionState::entry_is_generic_original(
    const FunctionEntry& entry) const noexcept -> bool {
    // Lifetime-only declarations (fn f<'a>(r: &'a u32)) carry no
    // monomorphization parameters: they enter the module and take direct
    // calls like plain functions — only non-lifetime, non-const
    // parameters make an original generic.
    if (entry.is_instance || entry.decl == nullptr) {
        return false;
    }
    for (std::uint32_t index = 0U; index < entry.decl->generic_count; index += 1U) {
        const ast::GenericParam* param = entry.decl->generics[index];
        if (param != nullptr && !param->is_const
            && !sema::builtin::is_lifetime_id(param->name_id)) {
            return true;
        }
    }
    return false;
}

// CEP:ID: TIR-172
// CEP:WHAT: Resolves the explicit generic-argument list of one call onto concrete TIR types under the active bindings.
// CEP:WHY: A call site's as_type list names the substitution (no inference, TTH-005 TYPE-005); instance minting needs the resolved TIR form for dedup and body lowering, and nested generic calls inside an instance body resolve their arguments under the enclosing bindings.
// CEP:STATUS: complete
// CEP:FAILURE: returns nullopt when the list is missing or its arity differs from the declaration's generic_count; the caller fails with type_generic_argument_required (the internal consistency path — sema rejected those programs first).
// CEP:ASSUMES: call.as_type carries the explicit list (the parser's postfix ::<T> attaches it to the call node); single-argument lists that are not type_generic nodes wrap one argument; resolve_type consults generic_bindings so generic arguments can themselves name enclosing parameters.
// CEP:COST: O(generic parameters x type size) with recursion bounded by the parse depth.
// CEP:EVIDENCE: tests/unit/ir/tir_cases_generic.cpp argument-resolution cases.
[[nodiscard]] auto TirBuilder::FunctionState::resolve_instance_args(
    const ast::Expr& call, const ast::FnDecl& generic_decl) noexcept
    -> std::optional<std::vector<TirType>> {
    const ast::TypeExpr* list = call.as_type;
    if (list == nullptr) {
        return std::nullopt;
    }
    std::vector<TirType> resolved{};
    const bool wrapped = list->kind == ast::NodeKind::type_generic;
    const std::uint32_t supplied = wrapped ? list->arg_count : 1U;
    if (supplied != generic_decl.generic_count) {
        return std::nullopt;
    }
    if (!wrapped) {
        resolved.push_back(resolve_type(list));
        return resolved;
    }
    resolved.reserve(supplied);
    for (std::uint32_t index = 0U; index < supplied; index += 1U) {
        const ast::TypeExpr* argument = list->args != nullptr ? list->args[index] : nullptr;
        if (argument == nullptr) {
            return std::nullopt;
        }
        resolved.push_back(resolve_type(argument));
    }
    return resolved;
}

// CEP:ID: TIR-173
// CEP:WHAT: Mints or finds the concrete instance of one generic original: entries dedupe on (original index, resolved argument types).
// CEP:WHY: Aggressive monomorphization shares nothing between distinct argument sets and shares one specialized body between all sites naming the same arguments; the instance table grows at call sites so nested generic calls inside a lowered body join the worklist deterministically (TTH-014 section 9.6; budget per TTH-014-OQ-052).
// CEP:STATUS: complete
// CEP:FAILURE: returns nullptr and reports driver_capacity_exceeded once when the instantiation budget (core::k_max_instantiations) is exceeded, or when the specialization chain depth passes core::k_max_instantiation_depth; the caller surfaces the failure through the call lowering.
// CEP:ASSUMES: args matches the original's generic_count (resolve_instance_args checked); the original's entry stays valid because instance minting only appends to the table and callers copy the facts they need before any later mint can reallocate.
// CEP:COST: O(instances x generic parameters) linear dedup scan per mint; every mint is one appended entry.
// CEP:EVIDENCE: tests/unit/ir/tir_cases_generic.cpp dedup, nesting, and budget cases.
[[nodiscard]] auto TirBuilder::FunctionState::instance_for(
    std::uint32_t original_index, const std::vector<TirType>& args,
    std::uint32_t depth) noexcept -> const FunctionEntry* {
    if (args.empty() || original_index >= functions.size()) {
        return nullptr;
    }
    const ast::FnDecl* original_decl = functions[original_index].decl;
    if (original_decl == nullptr || original_decl->generic_count != args.size()) {
        return nullptr;
    }
    // Dedup: an instance exists iff original and every resolved argument
    // match. TirType equality is structural (kind, name, length, element).
    for (std::uint32_t index = 0U; index < functions.size(); index += 1U) {
        const FunctionEntry& candidate = functions[index];
        if (!candidate.is_instance || candidate.original_index != original_index) {
            continue;
        }
        bool same = candidate.instance_args.size() == args.size();
        for (std::size_t slot = 0U; same && slot < args.size(); slot += 1U) {
            same = tir_types_equal(candidate.instance_args[slot], args[slot]);
        }
        if (same) {
            return &candidate;
        }
    }
    if (instantiations >= core::k_max_instantiations) {
        fail(core::DiagId::driver_capacity_exceeded, original_decl->range);
        return nullptr;
    }
    if (depth > core::k_max_instantiation_depth) {
        fail(core::DiagId::driver_capacity_exceeded, original_decl->range);
        return nullptr;
    }
    instantiations += 1U;
    FunctionEntry instance{};
    instance.name_id = original_decl->name_id;
    instance.decl = original_decl;
    instance.index = static_cast<std::uint32_t>(functions.size());
    instance.is_method = functions[original_index].is_method;
    instance.self_kind = functions[original_index].self_kind;
    instance.has_self_param = functions[original_index].has_self_param;
    instance.is_instance = true;
    instance.original_index = original_index;
    instance.instantiation_depth = depth;
    instance.instance_args = args;
    // The instance takes its module output slot at mint time so callers can
    // emit call_direct.callee_id before the body lowers; the queue drain
    // order fills slots densely and deterministically.
    instance.module_index = static_cast<std::int32_t>(next_module_index);
    next_module_index += 1U;
    functions.push_back(instance);
    lowering_queue.push_back(instance.index);
    // The instance's signature resolves at mint time under ITS OWN generic
    // bindings (not the caller's): callers read param and return types the
    // moment the mint returns, before the queue ever reaches the body. The
    // caller's active bindings swap out for this resolution and restore after.
    {
        FunctionEntry& minted = functions.back();
        const std::vector<std::pair<std::uint32_t, TirType>> saved_bindings = generic_bindings;
        generic_bindings.clear();
        for (std::uint32_t slot = 0U; slot < original_decl->generic_count; slot += 1U) {
            const ast::GenericParam* param = original_decl->generics != nullptr
                ? original_decl->generics[slot] : nullptr;
            if (param != nullptr) {
                generic_bindings.emplace_back(param->name_id, minted.instance_args[slot]);
            }
        }
        minted.return_type = resolve_type(original_decl->return_type);
        for (std::uint32_t param = 0; param < original_decl->param_count; ++param) {
            const ast::Param* decl_param = original_decl->params[param];
            minted.param_types.push_back(decl_param != nullptr
                                            ? resolve_type(decl_param->type)
                                            : TirType{});
        }
        generic_bindings = saved_bindings;
    }
    return &functions.back();
}

// CEP:ID: TIR-174
// CEP:WHAT: Reports structural equality of two TIR types: same kind, name id, array length, and element chain.
// CEP:WHY: Instance dedup keys on resolved argument types, so two argument lists name the same instance exactly when every pair matches structurally (TTH-014 section 9.6; the checker's canonical types already normalized name aliases).
// CEP:STATUS: complete
// CEP:FAILURE: none; false for any differing component.
// CEP:ASSUMES: types came from resolve_type, so element chains are acyclic (arena-allocated per node).
// CEP:COST: O(type size) recursion bounded by the parse depth.
// CEP:EVIDENCE: tests/unit/ir/tir_cases_generic.cpp dedup case (two sites, one instance).
[[nodiscard]] auto tir_types_equal(const TirType& lhs, const TirType& rhs) noexcept -> bool {
    if (lhs.kind != rhs.kind || lhs.name_id != rhs.name_id
        || lhs.array_length != rhs.array_length) {
        return false;
    }
    if (lhs.element == nullptr || rhs.element == nullptr) {
        return lhs.element == rhs.element;
    }
    return tir_types_equal(*lhs.element, *rhs.element);
}

}  // namespace tether::ir

// CEP:ID: TIR-175
