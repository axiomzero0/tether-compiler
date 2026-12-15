// CEP:FILE: tests/conformance/conformance_main.cpp
// CEP:WHAT: spec conformance cases through the real driver pipeline: SYN-001 use after move, SYN-002 uninitialized read, SYN-003 unsafe operation outside an unsafe block, the Wave 2 assign-immutable rule, the golden hello.tth fixture compiled end to end from disk, and the TTH-006 verification profile rows: Profile B obligations directory, Profile C gate acceptance and rejections, and the violated-contract generation row.
// CEP:WHY: design.md section 16 makes the SYN rows mandatory semantic rejections and the golden fixture is the reference accept case for the whole pipeline (TTH-002 section 16, TTH-004, TTH-010); TTH-006 section 4.2 makes Profiles B and C mandatory verification behavior, so the obligations artifact, the verdict gate, and the honest generation-only contract must hold through the real driver.
// CEP:CLASS: CC
// CEP:STATUS: complete
// CEP:FAILURE: a failed assertion aborts the binary through the standard assert path; every rejection row also asserts its exact DiagId through a CountingSink.
// CEP:ASSUMES: run_source exercises lex, parse, typecheck, borrow, verify, TIR, and emission in order; the golden fixture directory is provided by the build; temp artifacts live under /tmp and are removed by the case that made them.
// CEP:COST: one full pipeline run per row.
// CEP:EVIDENCE: main() prints one pass line per row and exits zero only when every assertion holds.

#include "../unit/test_case.hpp"
#include "conformance_rows2.hpp"

#include <cassert>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "tether/core/diag.hpp"
#include "tether/core/diag_sink.hpp"
#include "tether/driver/driver.hpp"
#include "tether/verify/verify.hpp"

#ifndef CEP_GOLDEN_FIXTURE_DIR
#define CEP_GOLDEN_FIXTURE_DIR "tests/golden/fixtures"
#endif

namespace {
using tether::core::DiagId;
using tether::driver::ExitCode;
using tether::driver::Invocation;
using tether::driver::Options;
constexpr std::string_view kUseAfterMoveSource =
    "fn main() -> u32 effects { panic } {\n"
    "    let x: u32 = 5_u32;\n"
    "    let y: u32 = move x;\n"
    "    return x;\n"
    "}\n";
constexpr std::string_view kUninitializedReadSource =
    "fn main() -> u32 effects { panic } {\n"
    "    let x: u32;\n"
    "    return x;\n"
    "}\n";
// 0.2.1: &x forms a reference (safe to deref), so raw pointers arise by
// explicit integer cast — which itself demands an unsafe block.
constexpr std::string_view kUnsafeOutsideBlockSource =
    "fn main() -> u32 effects { panic } {\n"
    "    let p: *const u32 = 7_u32 as *const u32;\n"
    "    let v: u32 = *p;\n"
    "    return v;\n"
    "}\n";
constexpr std::string_view kAssignImmutableSource =
    "fn main() -> u32 effects { panic } {\n"
    "    let x: u32 = 1_u32;\n"
    "    x = 2_u32;\n"
    "    return x;\n"
    "}\n";
constexpr const char* kGoldenOutputPath = "conformance_golden.ll";
constexpr std::string_view kGoldenFixtureName = "hello.tth";

constexpr std::uint32_t kInputFileCountTwo = 2U;
constexpr std::string_view kGoldenDefineAdd = "define i32 @add(i32 %0, i32 %1)";
constexpr std::string_view kGoldenUaddIntrinsic = "llvm.uadd.with.overflow.i32";
constexpr std::string_view kGoldenPanicCall = "call void @tether_panic";
constexpr std::string_view kGoldenPhi = "phi i32";
constexpr std::string_view kGoldenIcmpEq = "icmp eq";

// The reference contracted fixture of TTH-006: one requires, one ensures
// binding result, and a checked add whose overflow path diverges.
constexpr std::string_view kContractedSource =
    "fn bump(small: u32, delta: u32) -> u32 effects { panic }\n"
    "requires small <= 2147483647_u32;\n"
    "ensures result >= small;\n"
    "{\n"
    "    let bumped: u32 = small + delta;\n"
    "    return bumped;\n"
    "}\n";

// A violated contract: the ensures cannot hold on the only return path, yet
// generation is not discharge and Profile B must still exit zero.
constexpr std::string_view kViolatedSource =
    "fn guarded(small: u32) -> u32 effects { panic }\n"
    "ensures result >= 1_u32;\n"
    "{\n"
    "    return 0_u32;\n"
    "}\n";

constexpr std::string_view kBumpObligationId = "tether.obl.bump.ensures.1";
constexpr std::string_view kBumpQueryFile = "bump.ensures.1.smt2";
constexpr std::string_view kBumpRequiresPayload = "small <= 2147483647_u32";
constexpr std::string_view kGuardedObligationId = "tether.obl.guarded.ensures.1";
constexpr std::string_view kGuardedPayload = "result >= 1_u32";

// The clean lex-stop source: a complete function whose tokens scan cleanly.
constexpr std::string_view kGoldenCleanSource =
    "fn main() -> u32 effects { panic } {\n"
    "    return 7_u32;\n"
    "}\n";

// A lex-only failure: the suffix q32 matches no literal type, so the error
// belongs to the lexer before any grammar sees the token stream.
// The payload-less enum-variant match fixture: three qualified variant arms
// compare the scrutinee against the declared discriminants.
constexpr std::string_view kEnumMatchSource =
    "#[copy]\n"
    "enum Color { Red, Green, Blue }\n"
    "\n"
    "fn pick(c: Color) -> u32 effects { panic } {\n"
    "    match c {\n"
    "        Color::Red => { 1_u32 }\n"
    "        Color::Green => { 2_u32 }\n"
    "        Color::Blue => { 3_u32 }\n"
    "    }\n"
    "}\n"
    "\n"
    "fn main() -> u32 effects { panic } {\n"
    "    return 0_u32;\n"
    "}\n";

// The inherent impl-method fixture: the receiver prepends to the call.
constexpr std::string_view kImplMethodSource =
    "impl u32 {\n"
    "    fn offset(self, extra: u32) -> u32 effects { panic } {\n"
    "        return extra;\n"
    "    }\n"
    "}\n"
    "\n"
    "fn main() -> u32 effects { panic } {\n"
    "    let base: u32 = 10_u32;\n"
    "    return base.offset(5_u32);\n"
    "}\n";

// The counted-loop fixture: a for loop over an integer range accumulates
// the bound index into a mutable total.
constexpr std::string_view kForCountedSource =
    "fn sum(limit: u32) -> u32 effects { panic } {\n"
    "    let mut total: u32 = 0_u32;\n"
    "    for i in 0_u32..limit {\n"
    "        total = total + i;\n"
    "    }\n"
    "    return total;\n"
    "}\n"
    "\n"
    "fn main() -> u32 effects { panic } {\n"
    "    return sum(5_u32);\n"
    "}\n";

// A continue inside a counted loop pins the latch contract: the plain
// (unchecked) add of a counter is the only permitted wrapping_add site, so
// exactly one plain `add` must appear in the emitted IR while the body's
// total accumulates through the checked-intrinsic form.
constexpr std::string_view kForContinueLatchSource =
    "fn sum_skip(limit: u32) -> u32 effects { panic } {\n"
    "    let mut total: u32 = 0_u32;\n"
    "    for i in 0_u32..limit {\n"
    "        if (i == 0_u32) {\n"
    "            continue;\n"
    "        }\n"
    "        total = total + i;\n"
    "    }\n"
    "    return total;\n"
    "}\n"
    "\n"
    "fn main() -> u32 effects { panic } {\n"
    "    return sum_skip(5_u32);\n"
    "}\n";

constexpr std::string_view kLexErrorSource =
    "fn main() -> u32 effects { panic } {\n"
    "    let bad: u32 = 1_q32;\n"
    "    return bad;\n"
    "}\n";

// CEP:WHAT: asserts one source is rejected by the pipeline with the given diagnostic id.
// CEP:WHY: every SYN row must name the exact violated rule through the sink, not merely exit nonzero.
// CEP:STATUS: complete
// CEP:FAILURE: aborts when the exit code is not diagnostics or the expected id is absent.
// CEP:ASSUMES: the source fails at exactly one stage of the pipeline.
// CEP:COST: one pipeline run plus a diagnostic scan.
// CEP:EVIDENCE: used by every rejection row of this suite.
// CEP:ID: TEST-400
auto assert_rejected_with(std::string_view source, DiagId expected) -> void {
    tether::core::CountingSink sink;
    Options options{};
    options.output_path = "conformance_reject.ll";
    const ExitCode code = Invocation::run_source(source, options, sink);
    assert(code == ExitCode::diagnostics);
    assert(sink.error_count() >= 1U);
    assert(!sink.diagnostics().empty());
    bool found = false;
    for (const tether::core::Diagnostic& diagnostic : sink.diagnostics()) {
        if (diagnostic.id == expected) {
            found = true;
        }
    }
    assert(found);
}

// CEP:WHAT: reads the golden fixture source from disk into a string.
// CEP:WHY: the golden row must compile the on-disk artifact itself, not an in-memory copy, so fixture and test stay in sync.
// CEP:STATUS: complete
// CEP:FAILURE: aborts when the fixture file is missing or empty.
// CEP:ASSUMES: CEP_GOLDEN_FIXTURE_DIR names the fixtures directory at build time.
// CEP:COST: one file read.
// CEP:EVIDENCE: golden accept row of this suite.
// CEP:ID: TEST-401
auto read_golden_fixture() -> std::string {
    const std::string path = std::string{CEP_GOLDEN_FIXTURE_DIR} + "/"
        + std::string{kGoldenFixtureName};
    std::FILE* in = std::fopen(path.c_str(), "rb");
    assert(in != nullptr);
    assert(std::fseek(in, 0, SEEK_END) == 0);
    const long size = std::ftell(in);
    assert(size > 0);
    std::rewind(in);
    std::string source(static_cast<std::size_t>(size), '\0');
    assert(std::fread(source.data(), 1U, source.size(), in) == source.size());
    std::fclose(in);
    return source;
}

// The conformance helpers move to namespace scope (conformance_helpers) so
// the rows2 translation unit can share them; the anonymous namespace above
// keeps the row fixtures private.
} // namespace

namespace conformance_helpers {

// CEP:WHAT: Creates a uniquely named directory path under /tmp, removing any leftover tree first.
// CEP:WHY: the Profile B and C rows need isolated obligations roots that tolerate a previous aborted run without stale artifacts; the rows2 file shares the same helpers through this namespace.
// CEP:STATUS: complete
// CEP:FAILURE: none; removal failures are ignored because a stale tree only risks extra files and the driver recreates the root.
// CEP:ASSUMES: /tmp is writable; the counter makes paths unique within one process run.
// CEP:COST: one remove_all attempt per call.
// CEP:EVIDENCE: used by every verification profile row of this suite and by conformance_rows2.cpp.
// CEP:ID: TEST-410
auto unique_temp_dir(const std::string& leaf) -> std::string {
    static std::uint32_t counter = 0U;
    counter += 1U;
    const std::string path = "/tmp/tether_conformance_" + std::to_string(counter) + "_" + leaf;
    std::error_code ignored{};
    static_cast<void>(std::filesystem::remove_all(path, ignored));
    return path;
}

// CEP:WHAT: Removes one directory tree, ignoring failures.
// CEP:WHY: cases must clean up their /tmp artifacts even when an assert path never ran.
// CEP:STATUS: complete
// CEP:FAILURE: none; a failed removal leaves an empty directory under /tmp at worst.
// CEP:ASSUMES: the path was created by unique_temp_dir of the same run or is already gone.
// CEP:COST: one remove_all attempt per call.
// CEP:EVIDENCE: used by every verification profile row of this suite.
// CEP:ID: TEST-411
auto drop_temp_tree(const std::string& path) -> void {
    std::error_code ignored{};
    static_cast<void>(std::filesystem::remove_all(path, ignored));
}

// CEP:WHAT: Writes one text file completely.
// CEP:WHY: the Profile C rows feed verdict files to the gate and they must land whole before run_source starts.
// CEP:STATUS: complete
// CEP:FAILURE: a failed fopen, a short write, or a failed fclose aborts through the assert contract.
// CEP:ASSUMES: the parent directory exists.
// CEP:COST: O(bytes).
// CEP:EVIDENCE: the Profile C rows of this suite.
// CEP:ID: TEST-412
auto write_text_file(const std::string& path, const std::string& content) -> void {
    std::FILE* out = std::fopen(path.c_str(), "w");
    assert(out != nullptr);
    const std::size_t written = std::fwrite(content.data(), 1U, content.size(), out);
    const bool closed = std::fclose(out) == 0;
    assert(closed);
    assert(written == content.size());
}

// CEP:WHAT: Reads one whole text file into a string.
// CEP:WHY: the Profile B rows assert on the manifest.json and query artifacts the driver wrote to disk.
// CEP:STATUS: complete
// CEP:FAILURE: a missing file, a failed seek, or a short read aborts through the assert contract.
// CEP:ASSUMES: the file is a regular readable file.
// CEP:COST: O(bytes).
// CEP:EVIDENCE: the Profile B rows of this suite.
// CEP:ID: TEST-413
auto read_text_file(const std::string& path) -> std::string {
    std::FILE* in = std::fopen(path.c_str(), "rb");
    assert(in != nullptr);
    assert(std::fseek(in, 0, SEEK_END) == 0);
    const long size = std::ftell(in);
    assert(size >= 0);
    std::rewind(in);
    std::string text(static_cast<std::size_t>(size), '\0');
    if (!text.empty()) {
        assert(std::fread(text.data(), 1U, text.size(), in) == text.size());
    }
    const bool closed = std::fclose(in) == 0;
    assert(closed);
    return text;
}
} // namespace conformance_helpers

namespace {

using conformance_helpers::drop_temp_tree;
using conformance_helpers::read_text_file;
using conformance_helpers::unique_temp_dir;
using conformance_helpers::write_text_file;

// CEP:WHAT: Reports whether the sink holds at least one diagnostic with the given id.
// CEP:WHY: the Profile C rejection rows must name the exact gate diagnostic, not merely exit nonzero.
// CEP:STATUS: complete
// CEP:FAILURE: a wrong answer surfaces as a failed assert in the calling row.
// CEP:ASSUMES: the sink keeps every diagnostic of the run in its records.
// CEP:COST: O(diagnostics) scan per call.
// CEP:EVIDENCE: the Profile C rejection rows of this suite.
// CEP:ID: TEST-414
auto sink_contains(const tether::core::CountingSink& sink, DiagId expected) -> bool {
    for (const tether::core::Diagnostic& diagnostic : sink.diagnostics()) {
        if (diagnostic.id == expected) {
            return true;
        }
    }
    return false;
}

// CEP:WHAT: proves SYN-001: an invalid ownership transfer (use after an explicit move) is rejected with use_after_move.
// CEP:WHY: affine ownership forbids any use of a moved-from place (TTH-004 sections 2.5 and 9.1).
// CEP:STATUS: complete
// CEP:FAILURE: the case fails when the program is accepted or the diagnostic id differs.
// CEP:ASSUMES: the explicit move form is `move x`.
// CEP:COST: one pipeline run.
// CEP:EVIDENCE: SYN-001 of design.md section 16.
auto check_syn001_use_after_move() -> void {
    assert_rejected_with(kUseAfterMoveSource, DiagId::use_after_move);
}

// CEP:WHAT: proves SYN-002: an uninitialized variable read is rejected with use_uninitialized.
// CEP:WHY: definite initialization requires a value before any read of a binding (TTH-004 section 9.3).
// CEP:STATUS: complete
// CEP:FAILURE: the case fails when the program is accepted or the diagnostic id differs.
// CEP:ASSUMES: a let without an initializer leaves the binding uninitialized.
// CEP:COST: one pipeline run.
// CEP:EVIDENCE: SYN-002 of design.md section 16.
auto check_syn002_uninitialized_read() -> void {
    assert_rejected_with(kUninitializedReadSource, DiagId::use_uninitialized);
}

// CEP:WHAT: proves SYN-003: an unsafe operation outside an unsafe block is rejected with unsafe_outside_block.
// CEP:WHY: raw-pointer dereference demands bare-unsafe authorization (TTH-010); safe code must not reach it.
// CEP:STATUS: complete
// CEP:FAILURE: the case fails when the program is accepted or the diagnostic id differs.
// CEP:ASSUMES: `*p` on a raw pointer is the privileged operation under test.
// CEP:COST: one pipeline run.
// CEP:EVIDENCE: SYN-003 of design.md section 16.
auto check_syn003_unsafe_outside_block() -> void {
    assert_rejected_with(kUnsafeOutsideBlockSource, DiagId::unsafe_outside_block);
}

// CEP:WHAT: proves the Wave 2 mutation-consent rule: assignment to a non-mut binding is rejected with assign_immutable.
// CEP:WHY: TTH-004 section 7 requires mutability consent; a plain let binding must reject writes by name.
// CEP:STATUS: complete
// CEP:FAILURE: the case fails when the program is accepted or the diagnostic id differs.
// CEP:ASSUMES: the target is a direct local binding, not a dereference.
// CEP:COST: one pipeline run.
// CEP:EVIDENCE: assign_immutable (5013) Wave 2 rule.
auto check_assign_immutable_rejected() -> void {
    assert_rejected_with(kAssignImmutableSource, DiagId::assign_immutable);
}

// CEP:WHAT: proves the golden hello.tth fixture compiles end to end from disk and its IR carries the expected lowering shapes.
// CEP:WHY: the fixture is the reference accept case: parameters, checked add, let mut assignment, an if/else join value, a three-arm match, and explicit return must all survive the real pipeline.
// CEP:STATUS: complete
// CEP:FAILURE: the case fails on any nonzero exit, any diagnostic, or a missing IR pattern.
// CEP:ASSUMES: the emitted textual IR is written to the working directory.
// CEP:COST: one pipeline run plus one file read.
// CEP:EVIDENCE: golden fixture tests/golden/fixtures/hello.tth.
// CEP:ID: TEST-402
auto check_golden_fixture_compiles() -> void {
    const std::string source = read_golden_fixture();
    tether::core::CountingSink sink;
    Options options{};
    options.output_path = kGoldenOutputPath;
    const ExitCode code = Invocation::run_source(source, options, sink);
    assert(code == ExitCode::success);
    assert(sink.error_count() == 0U);

    std::FILE* in = std::fopen(kGoldenOutputPath, "rb");
    assert(in != nullptr);
    assert(std::fseek(in, 0, SEEK_END) == 0);
    const long size = std::ftell(in);
    assert(size > 0);
    std::rewind(in);
    std::string text(static_cast<std::size_t>(size), '\0');
    assert(std::fread(text.data(), 1U, text.size(), in) == text.size());
    std::fclose(in);
    assert(std::remove(kGoldenOutputPath) == 0);

    assert(text.find(kGoldenDefineAdd) != std::string_view::npos);
    assert(text.find(kGoldenUaddIntrinsic) != std::string_view::npos);
    assert(text.find(kGoldenPanicCall) != std::string_view::npos);
    assert(text.find(kGoldenPhi) != std::string_view::npos);
    assert(text.find(kGoldenIcmpEq) != std::string_view::npos);
}

// CEP:WHAT: proves the Profile B artifact contract (TTH-006 section 4.2): a contracted program compiles and the obligations directory holds manifest.json with the obligation of record plus the bounded query file.
// CEP:WHY: Profile B reports generated obligations as retainable artifacts; the on-disk manifest and query, not stdout, are the observable evidence this harness checks.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit, a missing manifest.json, a missing obligation record, or a missing query file aborts through the assert contract.
// CEP:ASSUMES: the obligations directory is written before emission continues; the payload text of record is the raw source slice of the requires clause.
// CEP:COST: one full pipeline run plus three file reads.
// CEP:EVIDENCE: tether.obl.bump.ensures.1 and bump.ensures.1.smt2 under a fresh /tmp root.
// CEP:ID: TEST-403
auto check_profile_b_writes_obligations_dir() -> void {
    const std::string obligations_dir = unique_temp_dir("profile_b");
    const std::string output_path = obligations_dir + "_out.ll";
    tether::core::CountingSink sink;
    Options options{};
    options.output_path = output_path;
    options.obligations_dir = obligations_dir;
    options.profile = tether::verify::Profile::verification;
    const ExitCode code = Invocation::run_source(kContractedSource, options, sink);
    assert(code == ExitCode::success);
    assert(sink.error_count() == 0U);
    const std::string manifest_text = read_text_file(obligations_dir + "/manifest.json");
    assert(manifest_text.find(std::string(kBumpObligationId)) != std::string::npos);
    assert(manifest_text.find(std::string(kBumpRequiresPayload)) != std::string::npos);
    const std::string query = read_text_file(obligations_dir + "/" + std::string(kBumpQueryFile));
    assert(query.find("(check-sat)") != std::string::npos);
    assert(std::remove(output_path.c_str()) == 0);
    drop_temp_tree(obligations_dir);
}

// CEP:WHAT: proves the Profile C missing-verdicts arm: a gated run without a verdicts file exits nonzero with verify_missing_verdicts.
// CEP:WHY: a missing or malformed verdict file must fail the gate loudly instead of counting as silence (TTH-RULE-004).
// CEP:STATUS: complete
// CEP:FAILURE: a success exit or a missing gate diagnostic aborts through the assert contract.
// CEP:ASSUMES: load_verdicts yields an empty map for an absent file and the gate short-circuits on it.
// CEP:COST: one pipeline run through the gate.
// CEP:EVIDENCE: verify_missing_verdicts (9013) through the run_source sink.
// CEP:ID: TEST-404
auto check_profile_c_missing_verdicts_rejected() -> void {
    const std::string obligations_dir = unique_temp_dir("profile_c_missing");
    tether::core::CountingSink sink;
    Options options{};
    options.obligations_dir = obligations_dir;
    options.profile = tether::verify::Profile::verified;
    options.verdicts_path = obligations_dir + "_verdicts.txt";
    const ExitCode code = Invocation::run_source(kContractedSource, options, sink);
    assert(code == ExitCode::diagnostics);
    assert(sink.error_count() >= 1U);
    assert(sink_contains(sink, DiagId::verify_missing_verdicts));
    drop_temp_tree(obligations_dir);
}

// CEP:WHAT: proves the Profile C accept path: a verdicts file carrying every obligation proven and the assumption authorized lets the run exit zero through the full pipeline.
// CEP:WHY: the gate trusts discharged verdicts and authorized requires payloads, so an all-proven file compiles the module end to end (TTH-006 section 4.4).
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit, any diagnostic, or a missing emission artifact aborts through the assert contract.
// CEP:ASSUMES: the verdict line names tether.obl.bump.ensures.1 and the authorized line repeats the raw requires payload text.
// CEP:COST: one full pipeline run plus one file write.
// CEP:EVIDENCE: the proven/authorized verdicts file for the bump fixture.
// CEP:ID: TEST-405
auto check_profile_c_all_proven_passes() -> void {
    const std::string obligations_dir = unique_temp_dir("profile_c_proven");
    const std::string verdicts_path = obligations_dir + "_verdicts.txt";
    write_text_file(verdicts_path,
                    std::string("proven ") + std::string(kBumpObligationId) + "\n"
                        + std::string("authorized ") + std::string(kBumpRequiresPayload) + "\n");
    const std::string output_path = obligations_dir + "_out.ll";
    tether::core::CountingSink sink;
    Options options{};
    options.output_path = output_path;
    options.obligations_dir = obligations_dir;
    options.profile = tether::verify::Profile::verified;
    options.verdicts_path = verdicts_path;
    const ExitCode code = Invocation::run_source(kContractedSource, options, sink);
    assert(code == ExitCode::success);
    assert(sink.error_count() == 0U);
    assert(std::remove(output_path.c_str()) == 0);
    assert(std::remove(verdicts_path.c_str()) == 0);
    drop_temp_tree(obligations_dir);
}

// CEP:WHAT: proves the Profile C unproven arm: one unproven required obligation exits nonzero with verify_unproven_obligation.
// CEP:WHY: the gate trusts verdicts only when every required id is proven; an unproven entry must block compilation by name.
// CEP:STATUS: complete
// CEP:FAILURE: a success exit or a missing gate diagnostic aborts through the assert contract.
// CEP:ASSUMES: an unproven entry keeps the verdict map nonempty so the missing-verdicts arm does not fire first.
// CEP:COST: one pipeline run through the gate.
// CEP:EVIDENCE: verify_unproven_obligation (9010) through the run_source sink.
// CEP:ID: TEST-406
auto check_profile_c_unproven_obligation_rejected() -> void {
    const std::string obligations_dir = unique_temp_dir("profile_c_unproven");
    const std::string verdicts_path = obligations_dir + "_verdicts.txt";
    write_text_file(verdicts_path, std::string("unproven ") + std::string(kBumpObligationId) + "\n");
    tether::core::CountingSink sink;
    Options options{};
    options.obligations_dir = obligations_dir;
    options.profile = tether::verify::Profile::verified;
    options.verdicts_path = verdicts_path;
    const ExitCode code = Invocation::run_source(kContractedSource, options, sink);
    assert(code == ExitCode::diagnostics);
    assert(sink.error_count() >= 1U);
    assert(sink_contains(sink, DiagId::verify_unproven_obligation));
    assert(std::remove(verdicts_path.c_str()) == 0);
    drop_temp_tree(obligations_dir);
}

// CEP:WHAT: proves the honest generation contract: a violated contract (ensures result >= 1_u32 over a body returning 0_u32) still exits zero under Profile B because generation is not discharge, and the manifest records the obligation the harness will classify SAT.
// CEP:WHY: TTH-006 keeps the compiler and the proof harness separate; the compiler must never claim a verdict it cannot know, so this row pins generation-only behavior and the case name documents the violation.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit or a manifest without tether.obl.guarded.ensures.1 aborts through the assert contract.
// CEP:ASSUMES: the gate trusts verdicts by design, so violation detection belongs to the external harness, not to generation.
// CEP:COST: one full pipeline run plus one file read.
// CEP:EVIDENCE: tether.obl.guarded.ensures.1 with payload "result >= 1_u32" in the on-disk manifest.
// CEP:ID: TEST-407
auto check_violated_contract_generates_obligation() -> void {
    const std::string obligations_dir = unique_temp_dir("violated");
    const std::string output_path = obligations_dir + "_out.ll";
    tether::core::CountingSink sink;
    Options options{};
    options.output_path = output_path;
    options.obligations_dir = obligations_dir;
    options.profile = tether::verify::Profile::verification;
    const ExitCode code = Invocation::run_source(kViolatedSource, options, sink);
    assert(code == ExitCode::success);
    assert(sink.error_count() == 0U);
    const std::string manifest_text = read_text_file(obligations_dir + "/manifest.json");
    assert(manifest_text.find(std::string(kGuardedObligationId)) != std::string::npos);
    assert(manifest_text.find(std::string(kGuardedPayload)) != std::string::npos);
    assert(std::remove(output_path.c_str()) == 0);
    drop_temp_tree(obligations_dir);
}

// CEP:ID: TEST-420
// CEP:WHAT: proves multi-file compilation end to end through the real driver: two input files form one program, the pub-plus-import call resolves, and the merged IR carries both files' symbols.
// CEP:WHY: multi-file is the 0.1 compilation mode for any program that spans sources (TTH-002 sections 2.3 and 13.2); the driver rows pin the CLI contract the unit tests cannot reach.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit, a missing symbol from either file, or a wrong exit code aborts through the assert contract.
// CEP:ASSUMES: the lib file is listed before the main file; the merged output is one textual IR module.
// CEP:COST: two file writes plus one full pipeline run plus one output read.
// CEP:EVIDENCE: define i32 @add and define i32 @run in the emitted IR under a fresh /tmp root.
auto check_multifile_program_compiles() -> void {
    const std::string root = unique_temp_dir("multifile");
    std::filesystem::create_directories(root);
    write_text_file(root + "/lib.tth",
                    "module lib;\n"
                    "pub fn add(a: u32, b: u32) -> u32 effects { } { return a + b; }\n");
    write_text_file(root + "/main.tth",
                    "module main;\n"
                    "import lib;\n"
                    "fn run() -> u32 effects { } { return add(1_u32, 2_u32); }\n");
    const std::string output_path = root + "/out.ll";
    Options options{};
    options.input_paths = {root + "/lib.tth", root + "/main.tth"};
    options.output_path = output_path;
    const ExitCode code = Invocation::run(options);
    assert(code == ExitCode::success);
    const std::string text = read_text_file(output_path);
    assert(text.find("define i32 @add") != std::string::npos);
    assert(text.find("define i32 @run") != std::string::npos);
    drop_temp_tree(root);
}

// CEP:ID: TEST-421
// CEP:WHAT: proves the cross-file visibility gate through the real driver: a call into an imported module without the import line reports name_not_imported and exits with the diagnostics code.
// CEP:WHY: imports are the only cross-module visibility channel (TTH-002 section 2.3); the driver must turn the sema gate into the documented exit code.
// CEP:STATUS: complete
// CEP:FAILURE: the missing-import program compiling cleanly aborts through the assert contract.
// CEP:ASSUMES: the caller-supplied sink receives every diagnostic of the program.
// CEP:COST: two file writes plus one pipeline run that stops at typecheck.
// CEP:EVIDENCE: the name_not_imported record of the sink.
auto check_multifile_missing_import_rejected() -> void {
    const std::string root = unique_temp_dir("multifile_reject");
    std::filesystem::create_directories(root);
    write_text_file(root + "/lib.tth",
                    "module lib;\n"
                    "pub fn add(a: u32, b: u32) -> u32 effects { } { return a + b; }\n");
    write_text_file(root + "/main.tth",
                    "module main;\n"
                    "fn run() -> u32 effects { } { return add(1_u32, 2_u32); }\n");
    Options options{};
    options.input_paths = {root + "/lib.tth", root + "/main.tth"};
    options.output_path = root + "/out.ll";
    tether::core::CountingSink sink;
    const ExitCode code = Invocation::run(options, sink);
    assert(code == ExitCode::diagnostics);
    bool gate_seen = false;
    for (const auto& diagnostic : sink.diagnostics()) {
        if (diagnostic.id == tether::core::DiagId::name_not_imported) {
            gate_seen = true;
        }
    }
    assert(gate_seen);
    drop_temp_tree(root);
}

// CEP:ID: TEST-422
// CEP:WHAT: proves the option grammar accepts every non-option argument as one input file of the program.
// CEP:WHY: multi-file programs are plain input lists; the parse contract must keep input order and file count (TTH-002 section 2.3).
// CEP:STATUS: complete
// CEP:FAILURE: a lost or reordered input path aborts through the assert contract.
// CEP:ASSUMES: arguments arrive as null-terminated CLI strings.
// CEP:COST: one option parse.
// CEP:EVIDENCE: the parsed input_paths of the two-file invocation.
auto check_multifile_option_parse() -> void {
    const char* arguments[] = {"first.tth", "second.tth", "-O2", "-o", "out.ll"};
    const std::span<const char* const> span_arguments(arguments, 5U);
    const std::expected<Options, ExitCode> parsed = Invocation::parse(span_arguments);
    assert(parsed.has_value());
    assert(parsed.value().input_paths.size() == kInputFileCountTwo);
    assert(parsed.value().input_paths[0U] == "first.tth");
    assert(parsed.value().input_paths[1U] == "second.tth");
}

// CEP:ID: TEST-426
// CEP:WHAT: proves a for loop over an integer range compiles end to end as a counted loop with the header bound test and the counter step in the emitted IR.
// CEP:WHY: the counted-loop family is the 0.1 answer to TTH-016-OQ-022; the emitted code must show the comparison against the upper bound and the by-one advance of the counter.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit, any diagnostic, or a missing bound test and counter increment aborts through the assert contract.
// CEP:ASSUMES: the emitted artifact is textual IR; the range is exclusive.
// CEP:COST: one full pipeline run plus one file read.
// CEP:EVIDENCE: icmp ult and the add of 1 in the emitted IR of this fixture.
auto check_for_counted_loop_compiles() -> void {
    const std::string root = unique_temp_dir("for_counted");
    const std::string output_path = root + "_out.ll";
    tether::core::CountingSink sink;
    Options options{};
    options.output_path = output_path;
    const ExitCode code = Invocation::run_source(kForCountedSource, options, sink);
    assert(code == ExitCode::success);
    assert(sink.error_count() == 0U);
    const std::string text = read_text_file(output_path);
    assert(text.find("icmp ult i32") != std::string::npos);
    assert(text.find("add i32") != std::string::npos);
    drop_temp_tree(root);
}

// CEP:ID: TEST-427
// CEP:WHAT: proves a continue inside a counted loop lands in the latch block so the emitted IR carries exactly one plain counter add that runs on both the continue and natural back edges.
// CEP:WHY: a continue that jumped straight to the header would skip the counter increment and loop forever (review finding A1); the latch contract makes the increment the only plain add, so the count pins the shape textually.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit, any diagnostic, or a plain-add count other than one aborts through the assert contract.
// CEP:ASSUMES: the body's total accumulates through the checked add intrinsic, so plain add sites are counter advances only.
// CEP:COST: one full pipeline run plus one file read plus one substring count.
// CEP:EVIDENCE: exactly one plain "add i32" line in the emitted IR of this fixture.
auto check_for_continue_latch_compiles() -> void {
    const std::string root = unique_temp_dir("for_continue");
    const std::string output_path = root + "_out.ll";
    tether::core::CountingSink sink;
    Options options{};
    options.output_path = output_path;
    const ExitCode code = Invocation::run_source(kForContinueLatchSource, options, sink);
    assert(code == ExitCode::success);
    assert(sink.error_count() == 0U);
    const std::string text = read_text_file(output_path);
    // The body's checked adds print as llvm.uadd.with.overflow; a plain add
    // can only be the latch's counter advance, and it must exist exactly once.
    std::size_t plain_adds = 0U;
    for (std::size_t at = text.find("add i32", 0U);
         at != std::string::npos;
         at = text.find("add i32", at + 1U)) {
        const bool part_of_intrinsic = at >= 15U
            && text.compare(at - 15U, 15U, "llvm.uadd.with") == 0;
        if (!part_of_intrinsic) {
            plain_adds += 1U;
        }
    }
    assert(plain_adds == 1U);
    drop_temp_tree(root);
}

// CEP:ID: TEST-424
// CEP:WHAT: proves the payload-less enum-variant match compiles end to end and its IR compares the scrutinee against the declared discriminants.
// CEP:WHY: qualified variant arms are the enum decision surface (TTH-003 section 8.3); the flat 0.1 name space resolves Color::Red to the declared variant, and lowering must emit the discriminant chain.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit, any diagnostic, or a missing discriminant comparison in the emitted IR aborts through the assert contract.
// CEP:ASSUMES: implicit discriminants count from zero; the emitted artifact is textual IR.
// CEP:COST: one full pipeline run plus one file read.
// CEP:EVIDENCE: three icmp eq comparisons in the emitted IR of this fixture.
auto check_enum_variant_match_compiles() -> void {
    const std::string root = unique_temp_dir("enum_match");
    const std::string output_path = root + "_out.ll";
    tether::core::CountingSink sink;
    Options options{};
    options.output_path = output_path;
    const ExitCode code = Invocation::run_source(kEnumMatchSource, options, sink);
    assert(code == ExitCode::success);
    assert(sink.error_count() == 0U);
    const std::string text = read_text_file(output_path);
    assert(text.find("icmp eq i32") != std::string::npos);
    drop_temp_tree(root);
}

// CEP:ID: TEST-425
// CEP:WHAT: proves an inherent impl method call compiles end to end with the receiver as the first call argument.
// CEP:WHY: methods resolve through the checked model's method table with the receiver filling the self slot (TTH-002 section 13.3, TTH-014); the emitted call must carry both the receiver and the explicit operand.
// CEP:STATUS: complete
// CEP:FAILURE: a nonzero exit, any diagnostic, or a missing direct call in the emitted IR aborts through the assert contract.
// CEP:ASSUMES: the emitted artifact is textual IR; the by-value receiver lowers to the receiver value.
// CEP:COST: one full pipeline run plus one file read.
// CEP:EVIDENCE: call i32 @offset(i32 10, i32 5) in the emitted IR of this fixture.
auto check_impl_method_call_compiles() -> void {
    const std::string root = unique_temp_dir("impl_method");
    const std::string output_path = root + "_out.ll";
    tether::core::CountingSink sink;
    Options options{};
    options.output_path = output_path;
    const ExitCode code = Invocation::run_source(kImplMethodSource, options, sink);
    assert(code == ExitCode::success);
    assert(sink.error_count() == 0U);
    const std::string text = read_text_file(output_path);
    assert(text.find("call i32 @offset(i32 10, i32 5)") != std::string::npos);
    drop_temp_tree(root);
}

// CEP:ID: TEST-423
// CEP:WHAT: proves the --stop-after=lex stage boundary: a clean program stops at the lex summary without producing a codegen artifact and a lex-only error names exactly its lex diagnostic with no parse noise.
// CEP:WHY: the parser consumes tokens lazily, so the lex stop needs its own complete token pass; without it the flag fell through to full codegen and lex errors surfaced mixed with parse recovery records (TTH-002 section 15 stage summaries).
// CEP:STATUS: complete
// CEP:FAILURE: a missing stage summary, a produced output artifact, or one non-lex diagnostic in the error file aborts through the assert contract.
// CEP:ASSUMES: run_source writes artifacts only when codegen runs; the sink receives every record of the pass.
// CEP:COST: two lex passes plus one file-stat check.
// CEP:EVIDENCE: the "stage lex ok" summary and the isolated lex_invalid_suffix record.
auto check_stop_after_lex() -> void {
    const std::string root = unique_temp_dir("lex_stop");
    std::filesystem::create_directories(root);
    const std::string artifact = root + "/out.ll";
    tether::core::CountingSink sink;
    Options options{};
    options.output_path = artifact;
    options.stop_after = tether::driver::Stage::lex;
    const ExitCode clean = Invocation::run_source(kGoldenCleanSource, options, sink);
    assert(clean == ExitCode::success);
    assert(sink.error_count() == 0U);
    assert(!std::filesystem::exists(artifact));
    drop_temp_tree(root);

    tether::core::CountingSink error_sink;
    const ExitCode failed = Invocation::run_source(kLexErrorSource, options, error_sink);
    assert(failed == ExitCode::diagnostics);
    assert(error_sink.error_count() >= 1U);
    for (const tether::core::Diagnostic& diagnostic : error_sink.diagnostics()) {
        assert(diagnostic.id == DiagId::lex_invalid_suffix);
    }
    assert(sink_contains(error_sink, DiagId::lex_invalid_suffix));
}

const tether::test::CheckCase kCheckCases[] = {
    {"SYN-001_use_after_move", check_syn001_use_after_move},
    {"SYN-002_uninitialized_read", check_syn002_uninitialized_read},
    {"SYN-003_unsafe_outside_block", check_syn003_unsafe_outside_block},
    {"assign_immutable", check_assign_immutable_rejected},
    {"golden_hello_fixture", check_golden_fixture_compiles},
    {"profile_B_obligations_dir", check_profile_b_writes_obligations_dir},
    {"profile_C_missing_verdicts_rejected", check_profile_c_missing_verdicts_rejected},
    {"profile_C_all_proven_passes", check_profile_c_all_proven_passes},
    {"profile_C_unproven_obligation_rejected", check_profile_c_unproven_obligation_rejected},
    {"case_violated_contract_generates_obligation", check_violated_contract_generates_obligation},
    {"multifile_program_compiles", check_multifile_program_compiles},
    {"multifile_missing_import_rejected", check_multifile_missing_import_rejected},
    {"multifile_option_parse", check_multifile_option_parse},
    {"stop_after_lex_boundary", check_stop_after_lex},
    {"enum_variant_match_compiles", check_enum_variant_match_compiles},
    {"impl_method_call_compiles", check_impl_method_call_compiles},
    {"for_counted_loop_compiles", check_for_counted_loop_compiles},
    {"for_continue_latch_compiles", check_for_continue_latch_compiles},
};

}

// CEP:WHAT: runs every conformance case of all three tables in order and prints one pass line plus the total.
// CEP:WHY: the evidence contract is the printed pass count in deterministic table order; the second and third tables (conformance_rows2.cpp, conformance_rows3.cpp) extend the suite without leaving the print contract.
// CEP:STATUS: complete
// CEP:FAILURE: a failed assertion inside a case aborts the program before the summary line prints.
// CEP:ASSUMES: kCheckCases, kCheckCases2, and kCheckCases3 list every case function of this program exactly once.
// CEP:COST: one printf per case.
// CEP:EVIDENCE: the "passed 36 conformance cases" summary line of this binary.
// CEP:ID: TEST-408
auto main() -> int {
    constexpr std::size_t kTableCount = 4U;
    const tether::test::CheckCase* const tables[kTableCount] = {
        kCheckCases, kCheckCases2, kCheckCases3, kCheckCases4};
    const std::size_t counts[kTableCount] = {
        sizeof(kCheckCases) / sizeof(kCheckCases[0]), kCheckCases2Count,
        kCheckCases3Count, kCheckCases4Count};
    std::size_t total = 0U;
    for (std::size_t table = 0U; table < kTableCount; table += 1U) {
        for (std::size_t index = 0U; index < counts[table]; index += 1U) {
            tables[table][index].run();
            std::printf("pass %s\n", tables[table][index].name);
        }
        total += counts[table];
    }
    std::printf("passed %zu conformance cases\n", total);
    return 0;
}
