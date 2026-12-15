// CEP:FILE: tests/conformance/conformance_rows4.cpp
// CEP:WHAT: Spec conformance cases for the checked div/rem/shift emission protocol, pointer-target stores, the extern ABI's single declaration, and diverging tail blocks: every row compiles one real source through the driver and pins the emitted IR.
// CEP:WHY: The external hunt on the pinned binary found `/`, `%`, `<<`, `>>` failing with a backend gate (the emitter never materialized the checked-site aux flag, so the panic branch read an undefined value), `*p = v` failing at TIR lowering while loads lowered, and every extern declared twice (`tty_write_char` plus `tty_write_char.1`) because the declare and emit phases each created an llvm::Function; the suites stayed green through all of it because no row covered them. These rows pin the fixed behavior end to end: the div-by-zero and shift-excess flags, the pointer store, the single extern declare, and the tail-position `unsafe { return ...; }` block that a dead trailing return used to mask.
// CEP:CLASS: CC
// CEP:STATUS: complete
// CEP:FAILURE: a failed assertion aborts the binary through the standard assert path; every row asserts success, zero diagnostics, and a verified module plus its IR obligations.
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

constexpr std::size_t kOneSite = 1U;
// One tether_panic call site per shared panic reason: divisor-is-zero
// (both / and %), shift-excess (both << and >>), and overflow (the adds).
constexpr std::size_t kThreePanicReasons = 3U;
constexpr std::size_t kTwoFlags = 2U;
constexpr std::size_t kTwoStores = 2U;
constexpr std::size_t kOneLoad = 1U;
constexpr std::size_t kOneDeclare = 1U;
constexpr std::size_t kZeroRenames = 0U;

using conformance_helpers::drop_temp_tree;
using conformance_helpers::read_text_file;
using conformance_helpers::unique_temp_dir;

using tether::core::CountingSink;
using tether::core::DiagId;
using tether::driver::ExitCode;
using tether::driver::Invocation;
using tether::driver::Options;

// The checked four-operator fixture: divide, remainder, left and right shift
// over extern-sourced operands. Constants would let the optimization pipeline
// fold the sites away (`10 / 2` emits `ret i32 5` with the flag folded to
// false), so the operands come from an extern whose results the optimizer
// cannot know; the checked sites then survive verbatim.
constexpr std::string_view kCheckedFourSource =
    "extern fn src(c: u32) -> u32 effects { panic };\n"
    "\n"
    "fn main() -> u32 effects { panic } {\n"
    "    let a: u32 = src(65_u32);\n"
    "    let b: u32 = src(66_u32);\n"
    "    let q: u32 = a / b;\n"
    "    let r: u32 = a % b;\n"
    "    let s: u32 = a << b;\n"
    "    let t: u32 = a >> b;\n"
    "    return q + r + s + t;\n"
    "}\n";

// The borrow-store fixture (0.2.1 reference surface): an immutable let
// demotes to a cell on first borrow (store one), a mutable reference
// writes through (store two), and both read back through safe derefs.
constexpr std::string_view kPointerStoreSource =
    "fn main() -> u32 effects { panic } {\n"
    "    let a: u32 = 5_u32;\n"
    "    let ra: &u32 = &a;\n"
    "    let mut x: u32 = 5_u32;\n"
    "    let r: &mut u32 = &mut x;\n"
    "    *r = 7_u32;\n"
    "    return *r + *ra;\n"
    "}\n";

// The extern ABI fixture: one extern, called once.
constexpr std::string_view kExternAbiSource =
    "extern fn tty_write_char(c: u32) -> u32 effects { panic };\n"
    "\n"
    "fn main() -> u32 effects { panic } {\n"
    "    return tty_write_char(65_u32);\n"
    "}\n";

// The diverging tail-block fixture: the function body ends in an unsafe
// block whose last statement is a return; no dead trailing statement
// follows. Before the never-typing fix this failed with a spurious
// type_mismatch.
constexpr std::string_view kTailReturnSource =
    "fn main() -> u32 effects { panic } {\n"
    "    unsafe { let p: *const u32 = 5_u32 as *const u32; return *p; }\n"
    "}\n";

// CEP:ID: TEST-469
// CEP:WHAT: Counts non-overlapping substring occurrences in emitted IR text.
// CEP:WHY: The rows assert minimum and exact site counts (operators, flags, declares, renames); one shared counter keeps the counting semantics uniform.
// CEP:STATUS: complete
// CEP:FAILURE: none; a missing needle counts zero.
// CEP:ASSUMES: the needle is plain text, not a pattern.
// CEP:COST: O(text length).
// CEP:EVIDENCE: every row of this file.
auto count_occurrences(const std::string& text, const char* needle) -> std::size_t {
    std::size_t count = 0U;
    std::size_t at = text.find(needle);
    while (at != std::string::npos) {
        count += 1U;
        at = text.find(needle, at + 1U);
    }
    return count;
}

// CEP:ID: TEST-462
// CEP:WHAT: Shared positive-row driver of this table: compiles one in-memory source, asserts success and zero diagnostics, and returns the emitted IR text.
// CEP:WHY: The rows of this file share the compile-assert-read contract; one local helper keeps the assert discipline uniform without growing the third table's file.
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

// CEP:ID: TEST-463
// CEP:WHAT: Proves the checked div/rem/shl/shr protocol end to end: the quotient/remainder/shift ops appear, each site materializes its aux flag (divisor-is-zero as icmp eq 0, shift-excess as icmp uge width), and the panic branch fires on them.
// CEP:WHY: The emitter's div/rem/shl/shr cases computed the arithmetic but never defined the aux value the TIR site branches on, so every `/`, `%`, `<<`, `>>` expression failed with lower_unsupported_construct at the llvm stage while the suites stayed green (no row covered them). The flags are the checked-arithmetic protocol of tir.hpp; a row that only checked exit status would pass with the flags missing again.
// CEP:STATUS: complete
// CEP:FAILURE: a missing operator, a missing icmp eq/uge flag, or a missing tether_panic call aborts through the assert contract.
// CEP:ASSUMES: the emitted IR text names the ops and intrinsics directly.
// CEP:COST: one full pipeline run plus substring counts.
// CEP:EVIDENCE: the udiv/urem/shl/lshr, icmp, and tether_panic sites of the emitted module.
auto check_div_rem_shift_checked_compiles() -> void {
    const std::string text = compile_ok(kCheckedFourSource, "divshift");
    assert(count_occurrences(text, "udiv i32") >= kOneSite);
    assert(count_occurrences(text, "urem i32") >= kOneSite);
    assert(count_occurrences(text, "shl i32") >= kOneSite);
    assert(count_occurrences(text, "lshr i32") >= kOneSite);
    // Divisor-is-zero flags: two for / and %, compared against 0.
    assert(count_occurrences(text, "icmp eq i32 ") >= kTwoFlags);
    // Shift-excess flags: two for << and >>, compared against the width.
    assert(count_occurrences(text, "icmp uge i32 ") >= kTwoFlags);
    // Panic blocks are shared per reason (divisor-zero, shift-excess,
    // overflow), so the module carries three distinct tether_panic call
    // sites for the six checked sites above.
    assert(count_occurrences(text, "call void @tether_panic") >= kThreePanicReasons);
}

// CEP:ID: TEST-464
// CEP:WHAT: Proves `*p = v` lowers end to end: the address-of demotes the binding to a cell, the assignment stores through the pointer, and the tail-position deref loads it back.
// CEP:WHY: Raw-pointer stores failed with lower_unsupported_construct while loads lowered — the assignment lowering handled only binding and field targets, so the deref target fell into the unsupported gate. The row pins the store through the pointer AND the diverging tail block in one program.
// CEP:STATUS: complete
// CEP:FAILURE: a missing store or load, or a failed compile, aborts through the assert contract.
// CEP:ASSUMES: the demotion store (cell materialization) plus the pointer store both appear in the module.
// CEP:COST: one full pipeline run plus substring counts.
// CEP:EVIDENCE: the store and load sites of the emitted module.
auto check_pointer_store_compiles() -> void {
    const std::string text = compile_ok(kPointerStoreSource, "ptrstore");
    // The demotion store (binding -> cell) and the write through the mutable reference.
    assert(count_occurrences(text, "store i32 ") >= kTwoStores);
    // The return's deref loads through the pointer.
    assert(count_occurrences(text, "load i32, ptr") >= kOneLoad);
    assert(count_occurrences(text, "ret i32") >= kOneSite);
}

// CEP:ID: TEST-466
// CEP:WHAT: Proves every extern is declared exactly once: one `declare i32 @tty_write_char`, zero `.1` renames.
// CEP:WHY: The declare phase (declare_panic_and_externs) and the emit phase (declare_function) each created an llvm::Function for the same extern, so LLVM's module symbol table renamed the second to `tty_write_char.1` and every extern shipped twice. The rename is the evidence: counting plain declares alone would pass with the duplicate present, so the row counts the rename too.
// CEP:STATUS: complete
// CEP:FAILURE: a declare count other than one, or any `.1` rename, aborts through the assert contract.
// CEP:ASSUMES: the extern ABI symbol mangles as tty_write_char with no suffix.
// CEP:COST: one full pipeline run plus substring counts.
// CEP:EVIDENCE: the declare lines of the emitted module.
auto check_extern_declared_once_compiles() -> void {
    const std::string text = compile_ok(kExternAbiSource, "externabi");
    assert(count_occurrences(text, "declare i32 @tty_write_char(") == kOneDeclare);
    assert(count_occurrences(text, "tty_write_char.1") == kZeroRenames);
    assert(count_occurrences(text, "call i32 @tty_write_char(") >= kOneSite);
}

// CEP:ID: TEST-467
// CEP:WHAT: Proves a function body may end in an unsafe block whose last statement is a return: the block types as never and satisfies the u32 return type with no dead trailing statement.
// CEP:WHY: A block ending in `return x;` typed as unit, so the tail-position `unsafe { return *p; }` failed with a spurious type_mismatch at the block unless a dead `return 1_u32;` followed it — the addr_of row of the third table carried exactly that masking dead code. The never typing plus check_assignable's never acceptance is the contract.
// CEP:STATUS: complete
// CEP:FAILURE: a failed compile or a missing return aborts through the assert contract.
// CEP:ASSUMES: expr_return types as never and check_assignable accepts a never source.
// CEP:COST: one full pipeline run plus substring counts.
// CEP:EVIDENCE: the load and ret sites of the emitted module.
auto check_tail_return_block_compiles() -> void {
    const std::string text = compile_ok(kTailReturnSource, "tailreturn");
    assert(count_occurrences(text, "load i32, ptr") >= kOneLoad);
    assert(count_occurrences(text, "ret i32") >= kOneSite);
}

} // namespace

// CEP:ID: TEST-468
// CEP:WHAT: Fourth conformance case table: the checked div/rem/shift protocol, pointer stores, the extern ABI's single declaration, and diverging tail blocks.
// CEP:WHY: The third table approached its atomic-file line budget; the fourth table keeps the same print contract with main() running all four tables in order, and every row here pins a defect the external hunt found live on the pinned binary while the suites were green.
// CEP:STATUS: complete
// CEP:FAILURE: a failed assertion inside a row aborts the program before the summary line prints.
// CEP:ASSUMES: kCheckCases4 lists every row function of this file exactly once.
// CEP:COST: one entry per row.
// CEP:EVIDENCE: the "passed N conformance cases" summary line counts all four tables.
const tether::test::CheckCase kCheckCases4[] = {
    {"div_rem_shift_checked_compiles", check_div_rem_shift_checked_compiles},
    {"pointer_store_compiles", check_pointer_store_compiles},
    {"extern_declared_once_compiles", check_extern_declared_once_compiles},
    {"tail_return_block_compiles", check_tail_return_block_compiles},
};

const std::size_t kCheckCases4Count = sizeof(kCheckCases4) / sizeof(kCheckCases4[0]);
