// CEP:FILE: config/limits.hpp
// CEP:WHAT: Named limits and feature gates of the 0.1 feature profile, generated from and kept equal to include/tether/core/limits.hpp.
// CEP:WHY: The repository layout table names config/ as the home of named limits and feature gates so downstream stages include one stable path (chapter 50; TTH-002 section 15); the values stay the single authority of include/tether/core/limits.hpp and this header only re-exports them under the config prefix.
// CEP:CLASS: CC
// CEP:STATUS: complete
// CEP:FAILURE: include order does not matter; every constant carries the value of the core header, which static_asserts its ranges.
// CEP:ASSUMES: included after tether/core/limits.hpp is reachable on the include path.
// CEP:COST: compile-time constants only.
// CEP:EVIDENCE: the include path of CMakeLists.txt lists config/; every stage includes core/limits.hpp transitively.

#pragma once

#include "tether/core/limits.hpp"

namespace tether::config {

// 0.1 feature gates: every language surface outside this profile is OFF and
// its rejection is a named diagnostic, never a silent miscompile.
namespace feature {

// Monomorphized generic instantiation (TTH-014 section 9.6): ON — the TIR
// lowers every generic function only as concrete call-site specializations
// (instances deduped on the resolved explicit arguments, bounded by
// core::k_max_instantiations); uninstantiated originals never enter the
// module.
inline constexpr bool generic_instantiation = true;

// Tagged-union payload extraction in match arms (TTH-003 section 8.3):
// payload-bearing variant arms gate with lower_unsupported_construct.
inline constexpr bool enum_payload_extraction = false;

// Iterator-trait-driven for loops (TTH-016-OQ-022): counted loops over
// integer bounds lower; array and slice iteration gate.
inline constexpr bool iterator_trait_loops = false;

// Struct and aggregate literals in TIR (construction of nominal values).
inline constexpr bool aggregate_literals = false;

}  // namespace feature

}  // namespace tether::config

// CEP:ID: CONFIG-001
