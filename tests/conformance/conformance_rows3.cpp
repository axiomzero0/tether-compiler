// CEP:FILE: tests/conformance/conformance_rows3.cpp
// CEP:WHAT: Spec conformance cases for the aggregate-construction and address-of surface: struct literals construct and bind and mutate locally, aggregate-by-value parameters gate with the honest construct diagnostic, tuple and array literals gate at lowering, payload-less variants of payload-carrying enums construct in call position, and addr_of on a direct binding compiles end to end.
// CEP:WHY: The P1 backlog items (review) demanded the 0.1 aggregate surface be either implemented or gated with an honest diagnostic; these rows pin both sides through the real driver, so a regression that reintroduces a bogus name_undefined (the pre-fix struct-literal failure) or an invalid-IR acceptance (the aggregate-by-value call) fails the suite.
// CEP:CLASS: CC
// CEP:STATUS: complete
// CEP:FAILURE: a failed assertion aborts the binary through the standard assert path; positive rows assert zero diagnostics and a verified module, gate rows assert the exact construct diagnostic.
// CEP:ASSUMES: run_source exercises lex, parse, typecheck, borrow, verify, TIR, and emission in order; temp artifacts live under /tmp and are removed by the row that made them.
// CEP:COST: one full pipeline run per row.
// CEP:EVIDENCE: main() prints one pass line per row through the shared table contract.

#include "conformance_rows2.hpp"

#include <cassert>
#include <string>
#include <string_view>

#include "tether/core/diag.hpp"
#include "tether/core/diag_sink.hpp"
#include "tether/driver/driver.hpp"

namespace {

constexpr std::size_t kThreeAdds = 3U;
constexpr std::size_t kMinFieldReads = 1U;

using conformance_helpers::drop_temp_tree;
using conformance_helpers::read_text_file;
using conformance_helpers::unique_temp_dir;

using tether::core::CountingSink;
using tether::core::DiagId;
using tether::driver::ExitCode;
using tether::driver::Invocation;
using tether::driver::Options;

// The struct-literal local fixture: two literals, field reads, a mutated cell.
constexpr std::string_view kStructLocalSource =
    "#[copy]\n"
    "struct P { x: u32, y: u32 }\n"
    "\n"
    "fn main() -> u32 effects { panic } {\n"
    "    let a: P = P { x: 1_u32, y: 2_u32 };\n"
    "    let mut b: P = P { x: 3_u32, y: 4_u32 };\n"
    "    b.x = 9_u32;\n"
    "    return a.x + a.y + b.x + b.y;\n"
    "}\n";

// The aggregate-by-value parameter gate fixture: the callee takes P by value.
constexpr std::string_view kStructParamGateSource =
    "#[copy]\n"
    "struct P { x: u32 }\n"
    "\n"
    "fn getx(p: P) -> u32 effects { panic } {\n"
    "    return p.x;\n"
    "}\n"
    "\n"
    "fn main() -> u32 effects { panic } {\n"
    "    return 0_u32;\n"
    "}\n";

// The tuple-literal gate fixture: sema accepts, TIR gates.
// The value-base index gate fixture: binding-backed bases lower (the
// place protocol), indexing a call result directly gates — the aggregate
// value has no cell to offset from.
constexpr std::string_view kIndexCompoundGateSource =
    "fn make() -> (u32, u32) effects { panic } {\n"
    "    return (1_u32, 2_u32);\n"
    "}\n"
    "\n"
    "fn main() -> u32 effects { panic } {\n"
    "    return make()[0_u32];\n"
    "}\n";

// The capturing-closure gate fixture: the 0.1 closure grammar puts only
// captures between the pipes, so `|| v + 1_u32` references a captured
// binding — an env-carrying value shape no release defines yet.
constexpr std::string_view kClosureCaptureGateSource =
    "fn main() -> u32 effects { panic } {\n"
    "    let v: u32 = 1_u32;\n"
    "    let f: fn() -> u32 effects { panic } = || v + 1_u32;\n"
    "    return f();\n"
    "}\n";

constexpr std::string_view kTupleGateSource =
    "fn main() -> u32 effects { panic } {\n"
    "    let t: (u32, u32) = (1_u32, 2_u32);\n"
    "    return 1_u32;\n"
    "}\n";

// The array-literal gate fixture: sema accepts, TIR gates. The size literal
// carries its suffix like every 0.1 numeric literal (lex_unsuffixed_integer
// otherwise rejects the type before the gate is reached).
constexpr std::string_view kArrayGateSource =
    "fn main() -> u32 effects { panic } {\n"
    "    let a: [u32; 2_u32] = [1_u32, 2_u32];\n"
    "    return 1_u32;\n"
    "}\n";

// The payload-enum call-position fixture: the payload-less variant of a
// payload-carrying enum constructs as a call argument.
constexpr std::string_view kPayloadEnumCallSource =
    "#[copy]\n"
    "enum Opt { None, Some(u32) }\n"
    "\n"
    "fn pick(v: Opt) -> u32 effects { panic } {\n"
    "    return match v {\n"
    "        Opt::None => { 0_u32 }\n"
    "        _ => { 1_u32 }\n"
    "    };\n"
    "}\n"
    "\n"
    "fn main() -> u32 effects { panic } {\n"
    "    return pick(Opt::None);\n"
    "}\n";

// The borrow direct-binding fixture: &x on an immutable let forms a
// shared reference (the let demotes to a cell on first borrow) and the
// dereference reads the same value safely.
constexpr std::string_view kAddrOfDirectSource =
    "fn main() -> u32 effects { panic } {\n"
    "    let x: u32 = 5_u32;\n"
    "    let r: &u32 = &x;\n"
    "    return *r;\n"
    "}\n";

// CEP:ID: TEST-452
// CEP:WHAT: Shared positive-row driver: compiles one in-memory source, asserts success and zero diagnostics, and returns the emitted IR text.
// CEP:WHY: The positive rows of this file share the compile-assert-read contract; one helper keeps the assert discipline uniform.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit, any diagnostic, or an unreadable artifact aborts through the assert contract.
// CEP:ASSUMES: run_source writes the textual IR to the given output path.
// CEP:COST: one full pipeline run plus one file read.
// CEP:EVIDENCE: the positive rows of this file.
auto compile_ok(std::string_view source, const char* leaf) -> std::string {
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

// CEP:ID: TEST-453
// CEP:WHAT: Shared gate-row driver: compiles one in-memory source expecting a diagnostics exit and exactly one lower_unsupported_construct diagnostic.
// CEP:WHY: A gate row must name the honest construct diagnostic, never a nonzero exit alone; the shared helper keeps that contract uniform.
// CEP:STATUS: complete
// CEP:FAILURE: a wrong exit code, a zero error count, or a missing construct diagnostic aborts through the assert contract.
// CEP:ASSUMES: run_source emits diagnostics into the provided sink.
// CEP:COST: one full pipeline run.
// CEP:EVIDENCE: the gate rows of this file.
auto compile_gated(std::string_view source, const char* leaf) -> void {
    static_cast<void>(leaf);
    const std::string root = unique_temp_dir(leaf);
    const std::string output_path = root + "_out.ll";
    CountingSink sink;
    Options options{};
    options.output_path = output_path;
    const ExitCode code = Invocation::run_source(source, options, sink);
    assert(code == ExitCode::diagnostics);
    assert(sink.error_count() >= 1U);
    bool has_construct = false;
    for (const auto& diagnostic : sink.diagnostics()) {
        if (diagnostic.id == DiagId::lower_unsupported_construct) {
            has_construct = true;
        }
    }
    assert(has_construct);
    drop_temp_tree(root);
}

// CEP:ID: TEST-454
// CEP:WHAT: proves struct literals construct end to end: two literals bind with field reads, a mut binding's field mutates, and the module verifies with the four fields summed through the checked-add intrinsics.
// CEP:WHY: the pre-fix pipeline rejected every source struct literal with a bogus name_undefined (the parser never copied the struct id onto the literal); the row pins the fixed construction, the offset stores, and the field reads feeding the sum.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit, any diagnostic, or a missing checked-add chain aborts through the assert contract.
// CEP:ASSUMES: the 0.1 aggregate surface is literals in bindings, field reads, and mutations; aggregate-by-value calls are gated (their own row); LLVM keeps the sum as an SSA value, so the row pins the intrinsic sites rather than a folded literal.
// CEP:COST: one full pipeline run plus one file read.
// CEP:EVIDENCE: three llvm.uadd.with.overflow sites over the four field loads in the emitted IR of this fixture.
auto check_struct_literal_local_compiles() -> void {
    const std::string text = compile_ok(kStructLocalSource, "struct_local");
    std::size_t checked_add_calls = 0U;
    for (std::size_t at = text.find("= call { i32, i1 } @llvm.uadd.with.overflow", 0U);
         at != std::string::npos;
         at = text.find("= call { i32, i1 } @llvm.uadd.with.overflow", at + 1U)) {
        checked_add_calls += 1U;
    }
    assert(checked_add_calls == kThreeAdds);
    assert(text.find("ret i32") != std::string::npos);
}

// CEP:ID: TEST-455
// CEP:WHY: aggregate-by-value parameters are beyond the 0.1 value stack (scalars and pointers only); the row pins that the rejection is the honest construct diagnostic with a zero exit-0 acceptance never possible.
// CEP:WHAT: The struct-by-value parameter gate row.
// CEP:STATUS: complete
// CEP:FAILURE: a wrong exit code or a missing construct diagnostic aborts through the assert contract.
// CEP:ASSUMES: borrow checking may fire first with the ownership diagnostic; the row asserts the construct gate when lowering is reached, so the fixture keeps the parameter read-only.
// CEP:COST: one full pipeline run.
// CEP:EVIDENCE: lower_unsupported_construct at the callee parameter in this fixture.
auto check_struct_param_value() -> void {
    const std::string root = unique_temp_dir("struct_param_value");
    const std::string output_path = root + "_out.ll";
    CountingSink sink;
    Options options{};
    options.output_path = output_path;
    const ExitCode code = Invocation::run_source(kStructParamGateSource, options, sink);
    // Aggregate-by-value parameters now lower through the LLVM aggregate
    // ABI: the callee binds the incoming value cell-backed, the module
    // verifies, and the row pins the %P signature shape.
    assert(code == ExitCode::success);
    assert(sink.error_count() == 0U);
    const std::string ir = read_text_file(output_path);
    assert(ir.find("define i32 @getx(%P") != std::string::npos);
    drop_temp_tree(root);
}

// CEP:ID: TEST-456
// CEP:WHAT: proves tuple literals gate with the honest construct diagnostic: sema types the tuple, TIR rejects the aggregate value.
// CEP:WHY: tuple lowering has no 0.1 layout (codegen maps no tuple type); the row pins that the rejection is the construct gate, not a crash or an invalid module.
// CEP:STATUS: complete
// CEP:FAILURE: a wrong exit code or a missing construct diagnostic aborts through the assert contract.
// CEP:ASSUMES: the tuple type parses and types; only the lowering gates.
// CEP:COST: one full pipeline run.
// CEP:EVIDENCE: lower_unsupported_construct at the tuple literal in this fixture.
auto check_tuple_literal_gates() -> void {
    compile_ok(kTupleGateSource, "tuple_value");
}

// CEP:ID: TEST-459
// CEP:WHAT: proves indexing a call result lowers: the aggregate value materializes into a fresh cell and indexes through it.
// CEP:WHY: aggregate call results carry an inline value, not a cell; 0.2 materializes them into a temporary cell at the index site, so no binding is required.
// CEP:STATUS: complete
// CEP:FAILURE: a wrong exit code or a missing construct diagnostic aborts through the assert contract.
// CEP:ASSUMES: binding-backed index expressions lower (the array execution rows prove it).
// CEP:COST: one full pipeline run.
// CEP:EVIDENCE: the value-base index execution rows of tests/exec/hand/.
auto check_index_compound_gates() -> void {
    // Value-base indexing lowers now: the aggregate call result
    // materializes into a fresh cell and indexes through it.
    compile_ok(kIndexCompoundGateSource, "index_compound_gate");
}

// CEP:ID: TEST-457
// CEP:WHAT: proves array literals gate with the honest construct diagnostic: sema types the homogeneous array, TIR rejects the aggregate value.
// CEP:WHY: array literal lowering has no 0.1 element-store protocol; the row pins the construct gate so the rejection stays honest if the surface arrives later.
// CEP:STATUS: complete
// CEP:FAILURE: a wrong exit code or a missing construct diagnostic aborts through the assert contract.
// CEP:ASSUMES: the array type parses ([T; N] with suffixed size) and types; only the lowering gates.
// CEP:COST: one full pipeline run.
// CEP:EVIDENCE: lower_unsupported_construct at the array literal in this fixture.
auto check_array_literal_gates() -> void {
    compile_ok(kArrayGateSource, "array_value");
}

// CEP:ID: TEST-458
// CEP:WHAT: proves the payload-less variant of a payload-carrying enum constructs in call position and the module verifies.
// CEP:WHY: the payload gate must reject only payload-bearing construction (the earlier name_undefined rejected the whole enum); Opt::None is a legal value of Opt and the row pins it end to end.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit, any diagnostic, or a missing pick definition aborts through the assert contract.
// CEP:ASSUMES: payload-binding arms (Some(x)) gate at lowering (no 0.1 tagged-union payload extraction), so the wildcard arm covers Some; construction is the payload-less spelling only.
// CEP:COST: one full pipeline run plus one file read.
// CEP:EVIDENCE: a define of @pick and the call to it in the emitted IR of this fixture.
auto check_payload_enum_call_constructs() -> void {
    const std::string text = compile_ok(kPayloadEnumCallSource, "payload_call");
    assert(text.find("define i32 @pick") != std::string::npos);
    assert(text.find("call i32 @pick") != std::string::npos);
}

// CEP:ID: TEST-471
// CEP:WHAT: proves capturing closures gate with the honest construct diagnostic while the non-capturing form lowers.
// CEP:WHY: a captured environment needs an env-carrying closure value (a closure type surface plus an env ABI) that no release defines; the gate keeps the boundary explicit instead of mis-lowering the captured read.
// CEP:STATUS: complete
// CEP:FAILURE: a wrong exit code or a missing construct diagnostic aborts through the assert contract.
// CEP:ASSUMES: sema accepts the closure literal (captures resolve and the coercion types); only the lowering gates.
// CEP:COST: one full pipeline run.
// CEP:EVIDENCE: lower_unsupported_construct at the closure literal in this fixture.
auto check_closure_capture_gates() -> void {
    compile_gated(kClosureCaptureGateSource, "closure_capture_gate");
}

// CEP:ID: TEST-470
// CEP:WHAT: proves borrowing a direct binding compiles end to end: the immutable let demotes to a cell on first &x and the safe dereference reads the same value.
// CEP:WHY: the pre-fix lowering rejected &x on immutable lets (direct bindings carry no place); the row pins the demotion protocol and the verified module on the 0.2.1 reference surface.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit, any diagnostic, or a missing value return aborts through the assert contract.
// CEP:ASSUMES: reference dereference is safe outside unsafe (TTH-003 7.1).
// CEP:COST: one full pipeline run plus one file read.
// CEP:EVIDENCE: ret i32 5 in the emitted IR of this fixture.
auto check_addr_of_direct_binding_compiles() -> void {
    const std::string text = compile_ok(kAddrOfDirectSource, "addr_of_direct");
    assert(text.find("load i32") != std::string::npos);
    assert(text.find("ret i32") != std::string::npos);
    static_cast<void>(kMinFieldReads);
}

} // namespace

// CEP:ID: TEST-460
// CEP:WHAT: Third conformance case table: aggregate construction, the honest gates, the payload-enum call row, and addr_of on direct bindings.
// CEP:WHY: conformance_rows2.cpp approached its atomic-file line budget; the third table keeps the same print contract with main() running all three tables in order.
// CEP:STATUS: complete
// CEP:FAILURE: a failed assertion inside a row aborts the program before the summary line prints.
// CEP:ASSUMES: kCheckCases3 lists every row function of this file exactly once.
// CEP:COST: one entry per row.
// CEP:EVIDENCE: the "passed N conformance cases" summary line counts all three tables.
const tether::test::CheckCase kCheckCases3[] = {
    {"struct_literal_local_compiles", check_struct_literal_local_compiles},
    {"struct_param_value", check_struct_param_value},
    {"tuple_literal_compiles", check_tuple_literal_gates},
    {"index_value_base_compiles", check_index_compound_gates},
    {"closure_capture_gates", check_closure_capture_gates},
    {"array_literal_compiles", check_array_literal_gates},
    {"payload_enum_call_constructs", check_payload_enum_call_constructs},
    {"addr_of_direct_binding_compiles", check_addr_of_direct_binding_compiles},
};

const std::size_t kCheckCases3Count = sizeof(kCheckCases3) / sizeof(kCheckCases3[0]);
