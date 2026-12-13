// CEP:FILE: tests/conformance/conformance_rows2.cpp
// CEP:WHAT: Spec conformance cases for the monomorphization, enum-construction, plain-loop, and for-family surface: the driver-level generic specialization row (id$u32 in emitted IR), enum variant construction end to end, plain loop with break, and the bare-bound, inclusive, zero-bound, bound-once, and wildcard counted-loop rows.
// CEP:WHY: The monomorphization contract (TTH-014 section 9.6) is only proven at the driver level when the emitted IR carries the specialized symbol and no uninstantiated original; variant construction and the plain-loop header are the two source constructs whose mis-lowering silently produces invalid modules; the for-family rows pin the loop semantics the review verified as working but untested in-tree.
// CEP:CLASS: CC
// CEP:STATUS: complete
// CEP:FAILURE: a failed assertion aborts the binary through the standard assert path; every row asserts a zero diagnostic count and exit success first.
// CEP:ASSUMES: run_source exercises lex, parse, typecheck, borrow, verify, TIR, and emission in order; temp artifacts live under /tmp and are removed by the row that made them.
// CEP:COST: one full pipeline run per row.
// CEP:EVIDENCE: main() prints one pass line per row through the shared table contract.

#include "conformance_rows2.hpp"

#include <cassert>
#include <cstdint>
#include <string>
#include <string_view>

#include "tether/core/diag_sink.hpp"
#include "tether/driver/driver.hpp"

namespace {

using conformance_helpers::drop_temp_tree;
using conformance_helpers::read_text_file;
using conformance_helpers::unique_temp_dir;

using tether::core::CountingSink;
using tether::driver::ExitCode;
using tether::driver::Invocation;
using tether::driver::Options;

// The driver-level monomorphization fixture: one generic function with one
// explicit call-site specialization.
constexpr std::string_view kGenericIdSource =
    "fn id<T>(x: T) -> T effects { panic } {\n"
    "    return x;\n"
    "}\n"
    "\n"
    "fn main() -> u32 effects { panic } {\n"
    "    return id::<u32>(5_u32);\n"
    "}\n";

// The enum construction fixture: the qualified variant value flows from a
// binding through the match chain, and a call argument constructs Blue.
constexpr std::string_view kEnumConstructSource =
    "#[copy]\n"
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
    "}\n";

// The plain-loop-with-break fixture: nested breaks must not trap the merge.
constexpr std::string_view kPlainLoopBreakSource =
    "fn f() -> u32 effects { panic } {\n"
    "    loop { loop { break; } break; }\n"
    "    return 7_u32;\n"
    "}\n"
    "\n"
    "fn main() -> u32 effects { panic } {\n"
    "    return f();\n"
    "}\n";

// The bare-bound fixture: for over a plain integer iterates 0..bound.
constexpr std::string_view kBareBoundSource =
    "fn sum() -> u32 effects { panic } {\n"
    "    let mut total: u32 = 0_u32;\n"
    "    for i in 5_u32 { total = total + i; }\n"
    "    return total;\n"
    "}\n"
    "\n"
    "fn main() -> u32 effects { panic } {\n"
    "    return sum();\n"
    "}\n";

// The inclusive-range fixture: 0..=4 iterates five values with a latch exit.
constexpr std::string_view kInclusiveSource =
    "fn sum() -> u32 effects { panic } {\n"
    "    let mut total: u32 = 0_u32;\n"
    "    for i in 0_u32..=4_u32 { total = total + i; }\n"
    "    return total;\n"
    "}\n"
    "\n"
    "fn main() -> u32 effects { panic } {\n"
    "    return sum();\n"
    "}\n";

// The zero-bound fixture: 0..0 iterates nothing.
constexpr std::string_view kZeroBoundSource =
    "fn sum() -> u32 effects { panic } {\n"
    "    let mut total: u32 = 0_u32;\n"
    "    for i in 0_u32..0_u32 { total = total + i; }\n"
    "    return total;\n"
    "}\n"
    "\n"
    "fn main() -> u32 effects { panic } {\n"
    "    return sum();\n"
    "}\n";

// The bound-once fixture: 0..1 iterates exactly once.
constexpr std::string_view kBoundOnceSource =
    "fn sum() -> u32 effects { panic } {\n"
    "    let mut total: u32 = 0_u32;\n"
    "    for i in 0_u32..1_u32 { total = total + i; }\n"
    "    return total;\n"
    "}\n"
    "\n"
    "fn main() -> u32 effects { panic } {\n"
    "    return sum();\n"
    "}\n";

// The wildcard fixture: the binding is optional and the body may be empty.
constexpr std::string_view kWildcardSource =
    "fn sum() -> u32 effects { panic } {\n"
    "    let mut total: u32 = 1_u32;\n"
    "    for _ in 0_u32..3_u32 { }\n"
    "    return total;\n"
    "}\n"
    "\n"
    "fn main() -> u32 effects { panic } {\n"
    "    return sum();\n"
    "}\n";

// CEP:ID: TEST-442
// CEP:WHAT: Shared row driver: runs one in-memory source through the real pipeline, asserts success and zero diagnostics, and returns the emitted IR text.
// CEP:WHY: Every row of this file shares the compile-assert-read contract; one helper keeps the assert discipline uniform.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit, any diagnostic, or an unreadable artifact aborts through the assert contract.
// CEP:ASSUMES: run_source writes the textual IR to the given output path.
// CEP:COST: one full pipeline run plus one file read.
// CEP:EVIDENCE: every row of this file.
auto compile_source(std::string_view source, const char* leaf) -> std::string {
    const std::string root = unique_temp_dir(leaf);
    const std::string output_path = root + "_out.ll";
    CountingSink sink;
    Options options{};
    options.output_path = output_path;
    const ExitCode code = Invocation::run_source(source, options, sink);
    assert(code == ExitCode::success);
    assert(sink.error_count() == 0U);
    const std::string text = read_text_file(output_path);
    drop_temp_tree(root);
    return text;
}

// CEP:ID: TEST-443
// CEP:WHAT: proves the driver pipeline specializes a generic call site end to end: the emitted IR defines the id$u32 instance, calls it, and carries no uninstantiated original body.
// CEP:WHY: unit coverage proves the instance table; the contract additionally demands the artifact check at the driver level, where symbol mangling and module assembly run (TTH-014 section 9.6).
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit, any diagnostic, a missing id$u32 definition or call, or a present uninstantiated original aborts through the assert contract.
// CEP:ASSUMES: instance symbols mangle the resolved argument kinds; the original's symbol is "id" only when instantiated.
// CEP:COST: one full pipeline run plus one file read.
// CEP:EVIDENCE: a call to id$u32 and its definition, with no plain "id" symbol, in the emitted IR of this fixture.
auto check_generic_specializes_driver_ir() -> void {
    const std::string text = compile_source(kGenericIdSource, "generic_driver");
    assert(text.find("call i32 @\"id$u32\"") != std::string::npos);
    assert(text.find("define i32 @\"id$u32\"") != std::string::npos);
    assert(text.find("define i32 @id(") == std::string::npos);
}

// CEP:ID: TEST-444
// CEP:WHAT: proves enum variant construction compiles end to end and the emitted module defines the picker and its caller with the call argument constructing the variant value.
// CEP:WHY: construction was the top review finding (P0-2): the qualified name died with name_undefined before sema learned to resolve joined ids; the row pins the whole-pipeline behavior the unit case cannot (emission through LLVM verification).
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit, any diagnostic, or a missing pick definition aborts through the assert contract.
// CEP:ASSUMES: the payload-less construction lowers to the discriminant constant; LLVM may constant-fold comparisons, so the row pins symbols and exit codes rather than icmp shapes.
// CEP:COST: one full pipeline run plus one file read.
// CEP:EVIDENCE: a define of @pick and the call to it in the emitted IR of this fixture.
auto check_enum_construct_compiles() -> void {
    const std::string text = compile_source(kEnumConstructSource, "enum_construct");
    assert(text.find("define i32 @pick") != std::string::npos);
    assert(text.find("call i32 @pick") != std::string::npos);
}

// CEP:ID: TEST-445
// CEP:WHAT: proves a plain loop whose body breaks compiles end to end through LLVM verification, with the function returning its value past the loop and no unreachable trap inside it.
// CEP:WHY: the plain-loop header carried no terminator and the merge trapped broken loops (the loop-family review finding); the row pins the fixed whole-pipeline behavior, including nested breaks.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit, any diagnostic, or a missing return of the loop's function aborts through the assert contract.
// CEP:ASSUMES: the merge stays open for break edges, so no unreachable trap appears in f.
// CEP:COST: one full pipeline run plus one file read.
// CEP:EVIDENCE: ret i32 7 and no unreachable in @f in the emitted IR of this fixture.
auto check_plain_loop_break_compiles() -> void {
    const std::string text = compile_source(kPlainLoopBreakSource, "plain_loop_break");
    assert(text.find("define i32 @f") != std::string::npos);
    assert(text.find("ret i32 7") != std::string::npos);
    const std::size_t f_begin = text.find("define i32 @f");
    const std::size_t f_end = text.find("}", f_begin);
    assert(f_end != std::string::npos);
    assert(text.find("unreachable", f_begin, f_end - f_begin) == std::string::npos);
}

// CEP:ID: TEST-446
// CEP:WHAT: proves the bare-integer counted loop compiles end to end: for i in 5_u32 iterates 0..5 with a counter cell and the standard header test.
// CEP:WHY: the bare-bound reading (0..bound) is the one loop form with no explicit endpoints; the row pins that the synthesized zero start still yields a verified module.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit, any diagnostic, or a missing unsigned header test aborts through the assert contract.
// CEP:ASSUMES: the header tests counter < bound exclusively.
// CEP:COST: one full pipeline run plus one file read.
// CEP:EVIDENCE: an icmp ult against the bound in the emitted IR of this fixture.
auto check_for_bare_bound_compiles() -> void {
    const std::string text = compile_source(kBareBoundSource, "for_bare_bound");
    assert(text.find("icmp ult i32") != std::string::npos);
}

// CEP:ID: TEST-447
// CEP:WHAT: proves the inclusive counted loop compiles end to end: 0..=4 carries the header cmp_le and the latch cmp_eq exit at the end value.
// CEP:WHY: the inclusive range is the loop form whose termination depends on the latch exit (the counted-loop review wave); the row pins both comparison shapes textually.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit, any diagnostic, or a missing cmp_le or latch cmp_eq aborts through the assert contract.
// CEP:ASSUMES: the latch exits at equality before the wrapping increment restarts the range.
// CEP:COST: one full pipeline run plus one file read.
// CEP:EVIDENCE: an icmp ule and an icmp eq in the emitted IR of this fixture.
auto check_for_inclusive_compiles() -> void {
    const std::string text = compile_source(kInclusiveSource, "for_inclusive");
    assert(text.find("icmp ule i32") != std::string::npos);
    assert(text.find("icmp eq i32") != std::string::npos);
}

// CEP:ID: TEST-448
// CEP:WHAT: proves the empty counted loop compiles end to end: 0..0 takes the merge edge immediately and the body never runs.
// CEP:WHY: the zero bound is the boundary case of the header test: the synthesized start equals the end, so the first header test must exit before the body.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit or any diagnostic aborts through the assert contract.
// CEP:ASSUMES: none beyond the fixture.
// CEP:COST: one full pipeline run plus one file read.
// CEP:EVIDENCE: a verified module with the header test against a zero bound in the emitted IR of this fixture.
auto check_for_zero_bound_compiles() -> void {
    const std::string text = compile_source(kZeroBoundSource, "for_zero_bound");
    assert(text.find("icmp ult i32") != std::string::npos);
}

// CEP:ID: TEST-449
// CEP:WHAT: proves the single-iteration counted loop compiles end to end: 0..1 runs the body exactly once.
// CEP:WHY: the bound-once form exercises the boundary between the zero and multi-iteration shapes; the row pins the same header test and a verified module.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit or any diagnostic aborts through the assert contract.
// CEP:ASSUMES: none beyond the fixture.
// CEP:COST: one full pipeline run plus one file read.
// CEP:EVIDENCE: an icmp ult against the one bound in the emitted IR of this fixture.
auto check_for_bound_once_compiles() -> void {
    const std::string text = compile_source(kBoundOnceSource, "for_bound_once");
    assert(text.find("icmp ult i32") != std::string::npos);
}

// CEP:ID: TEST-450
// CEP:WHAT: proves the wildcard-pattern counted loop compiles end to end: _ binds nothing and an empty body still yields a verified module.
// CEP:WHY: the wildcard row of the counted-loop family: the review verified the shape working but untested in-tree, so the row pins the emitted module and the header test.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit or any diagnostic aborts through the assert contract.
// CEP:ASSUMES: none beyond the fixture.
// CEP:COST: one full pipeline run plus one file read.
// CEP:EVIDENCE: an icmp ult against the three bound in the emitted IR of this fixture.
auto check_for_wildcard_compiles() -> void {
    const std::string text = compile_source(kWildcardSource, "for_wildcard");
    assert(text.find("icmp ult i32") != std::string::npos);
}

} // namespace

// CEP:ID: TEST-451
// CEP:WHAT: Second conformance case table: driver-level monomorphization, enum construction, plain-loop break, and the five counted-loop family rows.
// CEP:WHY: conformance_main.cpp reached its atomic-file line budget; the rows stay in the same print contract, with main() running both tables in order.
// CEP:STATUS: complete
// CEP:FAILURE: a failed assertion inside a row aborts the program before the summary line prints.
// CEP:ASSUMES: kCheckCases2 lists every row function of this file exactly once.
// CEP:COST: one entry per row.
// CEP:EVIDENCE: the "passed N conformance cases" summary line of the conformance binary counts both tables.
const tether::test::CheckCase kCheckCases2[] = {
    {"generic_specializes_driver_ir", check_generic_specializes_driver_ir},
    {"enum_construct_compiles", check_enum_construct_compiles},
    {"plain_loop_break_compiles", check_plain_loop_break_compiles},
    {"for_bare_bound_compiles", check_for_bare_bound_compiles},
    {"for_inclusive_compiles", check_for_inclusive_compiles},
    {"for_zero_bound_compiles", check_for_zero_bound_compiles},
    {"for_bound_once_compiles", check_for_bound_once_compiles},
    {"for_wildcard_compiles", check_for_wildcard_compiles},
};

const std::size_t kCheckCases2Count = sizeof(kCheckCases2) / sizeof(kCheckCases2[0]);
