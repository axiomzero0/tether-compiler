// CEP:FILE: include/tether/sema/typecheck.hpp
// CEP:WHAT: Name resolution, explicit type checking, effect checking, and match exhaustiveness analysis (TTH-003, TTH-007, TTH-016).
// CEP:WHY: Tether performs full compiler analysis but never inference; this stage validates every declared type, effect, and pattern and rejects reserved constructs.
// CEP:CLASS: CC
// CEP:STATUS: complete
// CEP:FAILURE: emits type_*/name_*/effect_*/match_* diagnostics; a failed check yields an error count above zero and no downstream lowering.
// CEP:ASSUMES: AST comes from the parser without fatal errors; the checked model is consumed by the borrow checker and the TIR builder.
// CEP:COST: O(AST nodes) per pass; bounded instantiation budget per TTH-014-OQ-052.
// CEP:EVIDENCE: unit tests tests/unit/sema/; conformance tests SYN-001 through SYN-003.

#pragma once

#include <cstdint>
#include <span>
#include <string_view>

#include "tether/ast/ast.hpp"
#include "tether/core/arena.hpp"
#include "tether/core/diag.hpp"
#include "tether/sema/types.hpp"

namespace tether::sema {

enum class Effect : std::uint8_t {
    io = 0,
    alloc,
    panic,
    atomic,
    volatile_,
    block,
    unsafe_,
    count,
};

struct TypeCheckState;

struct FunctionModel {
    std::uint32_t name_id = 0;
    const tether::ast::FnDecl* decl = nullptr;
    Type* return_type = nullptr;
    std::uint32_t effects_mask = 0;
    std::uint32_t unsafe_authorities_mask = 0;
    // Method context: methods share the flat name space with free functions,
    // so lowering must separate them to resolve receiver-shaped calls
    // (methods register without a global name; TTH-002 section 13.3).
    bool is_method = false;
    std::uint8_t self_kind = 0;
    // The impl target type for methods: the receiver's declared type, used
    // by lowering to type the self parameter (null for free functions).
    Type* method_target = nullptr;
};

struct CheckedProgram {
    tether::ast::Module* module = nullptr;
    FunctionModel* functions = nullptr;
    std::uint32_t function_count = 0;
};

class TypeChecker {
public:
    TypeChecker(tether::core::BumpArena& arena, tether::core::DiagSink& sink) noexcept;

    [[nodiscard]] auto check(tether::ast::Module& module) noexcept -> bool;

    // Multi-file entry: checks the program's compilation units in import-
    // dependency order (CrossFileModel) with one shared name space; the
    // single-module overload delegates with a one-element span.
    [[nodiscard]] auto check(std::span<tether::ast::Module* const> modules) noexcept -> bool;

    // Qualified-value resolution hook: Enum::Variant names arrive as one
    // interned joined id, so the checker needs the interner to split them.
    auto set_name_text_resolver(void* context,
                                bool (*resolver)(void* context, std::uint32_t id,
                                                 std::string_view* text)) noexcept -> void;

    [[nodiscard]] auto result() const noexcept -> const CheckedProgram&;
    [[nodiscard]] auto error_count() const noexcept -> std::uint32_t;

private:
    auto visit_item(tether::ast::Node* item) noexcept -> void;
    auto visit_function(tether::ast::FnDecl& decl) noexcept -> void;
    auto visit_struct(tether::ast::StructDecl& decl) noexcept -> void;
    auto visit_enum(tether::ast::EnumDecl& decl) noexcept -> void;
    auto visit_block(tether::ast::Block& block) noexcept -> void;
    auto visit_expr(tether::ast::Expr& expr) noexcept -> Type*;
    auto check_effects(tether::ast::FnDecl& decl) noexcept -> void;
    auto check_match_exhaustive(const tether::ast::Expr& match_expr) noexcept -> void;
    auto resolve_name(std::uint32_t name_id) noexcept -> Type*;
    auto canonical_type(const tether::ast::TypeExpr& type_expr) noexcept -> Type*;
    auto emit(tether::core::DiagId id, const tether::core::SourceRange& range) noexcept -> void;

    tether::core::BumpArena* arena_ = nullptr;
    tether::core::DiagSink* sink_ = nullptr;
    CheckedProgram model_{};
    std::uint32_t errors_ = 0;
    std::uint32_t instantiation_count_ = 0;
    TypeCheckState* state_ = nullptr;
    void* name_text_context_ = nullptr;
    bool (*name_text_resolver_)(void* context, std::uint32_t id, std::string_view* text) = nullptr;
};

[[nodiscard]] constexpr auto effect_bit(Effect effect) noexcept -> std::uint32_t {
    return 1U << static_cast<std::uint32_t>(effect);
}

}

// CEP:ID: SEMA-008
