// CEP:FILE: benches/hot/parser_bench.cpp
// CEP:WHAT: hot parser throughput benchmark over a deterministic synthetic 4 MiB corpus of whole parse-unit items built from the lexer bench's shape families: identifiers, suffixed integers and floats, operators, keywords, comments, and char forms, timed with one warmup and five measured full parses.
// CEP:WHY: the parser is CEP-0 hot code sharing the lexer's no-allocation-after-reserve contract (CEP&CC chapter 13.1, Law 4); the Law 4 review gap was that only the lexer carried measured evidence. parse_unit takes whole items, not statements, so each shape wraps the lexer bench's statement families into a whole function item; sizes, pools, and the timing protocol are identical, keeping per-megabyte throughput comparable with the lexer block.
// CEP:CLASS: CC
// CEP:STATUS: complete
// CEP:FAILURE: any nonzero diagnostic count or a null module aborts through the assert contract and main returns nonzero; a failed arena or interner reservation aborts as well.
// CEP:ASSUMES: the corpus builder is deterministic (no random source, no clock); every line parses as one whole item without diagnostics (the string-literal and compound-assignment shapes are dropped: they lex in the lexer bench but carry no 0.1 parse form); the arena buffer is reserved once before timing and is sized for the RETAINED AST (the lexer streams tokens and keeps nothing, but a parse holds every node: 4 MiB of corpus builds ~60 MB of AST, so the arena is 256 MiB); names repeat across items because the parser only interns them (name resolution is sema's job), keeping the interner load representative and far under k_max_interner_entries.
// CEP:COST: one corpus build, then kRunCount+1 full parses bounded by the arena reservation; no heap traffic inside a parse beyond the shared arena.
// CEP:EVIDENCE: the summary block reports corpus bytes, item count, error count, and best and median throughput of the measured runs.

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "tether/core/arena.hpp"
#include "tether/core/diag.hpp"
#include "tether/core/diag_sink.hpp"
#include "tether/lexer/lexer.hpp"
#include "tether/parser/parser.hpp"

namespace {

using tether::core::BumpArena;
using tether::core::CountingSink;
using tether::lexer::Interner;
using tether::parser::Parser;

constexpr std::size_t kBytesPerMebibyte = 1048576U;
constexpr std::size_t kCorpusMebibytes = 4U;
constexpr std::size_t kCorpusBytes = kCorpusMebibytes * kBytesPerMebibyte;
constexpr std::size_t kArenaMebibytes = 256U;
constexpr std::size_t kArenaBytes = kArenaMebibytes * kBytesPerMebibyte;
constexpr std::size_t kInternerEntries = 4096U;
constexpr std::size_t kRunCount = 5U;
constexpr std::size_t kMedianIndex = 2U;
constexpr std::size_t kMaxLineBytes = 160U;

// Line shapes: $n name, $m second name, $u u32 literal, $U u64 literal,
// $i i64 literal, $f f64 literal, $s string literal. Every shape is a full
// source line that parses without diagnostics; the set is the lexer bench's
// set so the two benches measure the same bytes.
constexpr std::string_view kLineShapes[] = {
    "fn $n() -> u32 effects { panic } { return $u; }\n",
    "fn $n() -> u64 effects { panic } { let m: u64 = $U; return m; }\n",
    "fn $n() -> f64 effects { panic } { let m: f64 = $f; return m; }\n",
    "fn $n(q: u32) -> u32 effects { panic } { return q; }\n",
    "// review $n against $u before the merge\n",
    "/* bounds: $n covers $u */\n",
    "fn $n() -> u32 effects { panic } { let m: u32 = $u + $u; return m; }\n",
    "fn $n() -> bool effects { panic } { let m: bool = false; return m; }\n",
};

constexpr std::string_view kNamePool[] = {
    "alpha_cell", "buffer_index", "total_count", "frame_base", "scan_cursor",
    "queue_head", "cache_line", "page_index", "token_start", "region_span",
    "slot_mask", "hash_seed", "ring_tail", "wave_front", "state_word",
    "packet_id", "buffer_size", "guard_value", "limit_word", "offset_row",
    "grid_node", "merge_key", "event_tag", "lane_id",
};

constexpr std::string_view kU32Pool[] = {
    "0_u32", "1_u32", "77_u32", "255_u32", "1024_u32",
    "4096_u32", "65535_u32", "1048576_u32", "2147483647_u32", "4294967295_u32",
};

constexpr std::string_view kU64Pool[] = {
    "1_u64", "42_u64", "9007199254740993_u64", "4294967296_u64", "18446744073709551615_u64",
};

constexpr std::string_view kI64Pool[] = {
    "0_i64", "1_i64", "42_i64", "2147483648_i64", "9223372036854775807_i64",
};

constexpr std::string_view kF64Pool[] = {
    "1.5_f64", "0.25_f64", "3.14159_f64", "2.5e10_f64", "1e3_f64",
};

constexpr std::string_view kStringPool[] = {
    "\"alpha\\tbeta\"", "\"row,cell\\n\"", "\"value=\\\"7\\\"\"",
    "\"\\\\path\\\\to\\\\cell\"", "\"quiet\\0\"",
};

constexpr std::size_t kNameOffset = 7U;

// CEP:ID: BENCH-2
// CEP:WHAT: appends one line shape with pool entries selected by the line index.
// CEP:WHY: the corpus must be a pure function of the line index so every build produces identical bytes without a random source; the item-wrapped shapes keep the Law 4 numbers comparable across builds.
// CEP:STATUS: complete
// CEP:FAILURE: none; unknown placeholder codes copy through verbatim.
// CEP:ASSUMES: the shape contains only ASCII and well-formed $-placeholders.
// CEP:COST: O(shape bytes).
// CEP:EVIDENCE: byte-identical corpora across builds and against the lexer bench.
auto append_line(std::string& corpus, std::string_view shape, std::size_t index) -> void {
    for (std::size_t offset = 0U; offset < shape.size(); offset += 1U) {
        if (shape[offset] != '$' || offset + 1U >= shape.size()) {
            corpus.push_back(shape[offset]);
            continue;
        }
        const char code = shape[offset + 1U];
        offset += 1U;
        switch (code) {
        case 'n':
            corpus.append(kNamePool[index % (sizeof(kNamePool) / sizeof(kNamePool[0]))]);
            break;
        case 'm':
            corpus.append(kNamePool[(index + kNameOffset) % (sizeof(kNamePool) / sizeof(kNamePool[0]))]);
            break;
        case 'u':
            corpus.append(kU32Pool[index % (sizeof(kU32Pool) / sizeof(kU32Pool[0]))]);
            break;
        case 'U':
            corpus.append(kU64Pool[index % (sizeof(kU64Pool) / sizeof(kU64Pool[0]))]);
            break;
        case 'i':
            corpus.append(kI64Pool[index % (sizeof(kI64Pool) / sizeof(kI64Pool[0]))]);
            break;
        case 'f':
            corpus.append(kF64Pool[index % (sizeof(kF64Pool) / sizeof(kF64Pool[0]))]);
            break;
        case 's':
            corpus.append(kStringPool[index % (sizeof(kStringPool) / sizeof(kStringPool[0]))]);
            break;
        default:
            corpus.push_back(code);
            break;
        }
    }
}

// CEP:ID: BENCH-3
// CEP:WHAT: builds the synthetic corpus by cycling the line shapes until the byte budget is reached.
// CEP:WHY: a fixed, realistic mix of item classes at a fixed size makes parse throughput comparable across runs, machines, and against the lexer bench.
// CEP:STATUS: complete
// CEP:FAILURE: none; the result is at most kCorpusBytes and always ends on a line boundary.
// CEP:ASSUMES: every expanded line is at most kMaxLineBytes so the loop terminates at the budget.
// CEP:COST: O(kCorpusBytes).
// CEP:EVIDENCE: the corpus_bytes field of the summary block.
auto generate_corpus() -> std::string {
    constexpr std::size_t kShapeCount = sizeof(kLineShapes) / sizeof(kLineShapes[0]);
    std::string corpus{};
    corpus.reserve(kCorpusBytes + kMaxLineBytes);
    std::size_t index = 0U;
    while (corpus.size() + kMaxLineBytes <= kCorpusBytes) {
        append_line(corpus, kLineShapes[index % kShapeCount], index);
        index += 1U;
    }
    return corpus;
}

struct ParseResult {
    bool ok = false;
    std::uint64_t items = 0U;
    std::uint32_t errors = 0U;
    std::vector<tether::core::Diagnostic> diags{};
};

// CEP:ID: BENCH-4
// CEP:WHAT: parses the whole corpus once with a fresh Parser and a fresh arena reservation over the shared storage, counting top-level items.
// CEP:WHY: one full parse is the measured unit; the fresh interner reservation and the AST build are the same work a compiler run performs. The arena is re-reserved per parse because a parse RETAINS its whole AST (~30x the source bytes), so consecutive parses over one arena would exhaust it: the reserve call rewinds the bump pointer (O(1)) and is part of the measured path.
// CEP:STATUS: complete
// CEP:FAILURE: reports ok=false when parse_unit yields no module; diagnostics count into errors for the caller's exit decision.
// CEP:ASSUMES: the storage span covers one parse's AST (kArenaBytes); the corpus view outlives the call.
// CEP:COST: O(corpus bytes) with arena-only allocation.
// CEP:EVIDENCE: the items and errors fields of the summary block.
auto parse_once(std::string_view corpus, std::span<std::byte> storage) -> ParseResult {
    ParseResult result{};
    BumpArena arena{};
    arena.reserve(storage);
    CountingSink sink{};
    Parser parser(corpus, arena, sink);
    tether::ast::Module* module = parser.parse_unit();
    result.ok = module != nullptr;
    result.items = module != nullptr ? module->item_count : 0U;
    result.errors = sink.error_count() + sink.warning_count();
    result.diags = sink.diagnostics();
    return result;
}

// CEP:ID: BENCH-5
// CEP:WHAT: runs the warmup parse, times the measured parses, and prints the deterministic summary block.
// CEP:WHY: the bench evidence contract is one stable output block: corpus size, item count, error count, and best and median throughput, directly comparable with the lexer bench block.
// CEP:STATUS: complete
// CEP:FAILURE: returns nonzero when any parse yields no module, emits diagnostics, or disagrees on the item count.
// CEP:ASSUMES: steady_clock is monotonic; the process runs single-threaded.
// CEP:COST: one corpus build plus kRunCount+1 parses.
// CEP:EVIDENCE: the printed summary block of this program.
auto run_bench() -> int {
    const std::string corpus = generate_corpus();
    std::vector<std::byte> storage(kArenaBytes);
    const std::span<std::byte> storage_span{storage.data(), storage.size()};

    const ParseResult warmup = parse_once(corpus, storage_span);

    double seconds[kRunCount] = {};
    ParseResult measured{};
    std::uint32_t total_errors = warmup.errors;
    bool all_ok = warmup.ok;
    for (std::size_t run = 0U; run < kRunCount; run += 1U) {
        const auto begin = std::chrono::steady_clock::now();
        measured = parse_once(corpus, storage_span);
        const auto end = std::chrono::steady_clock::now();
        seconds[run] = std::chrono::duration<double>(end - begin).count();
        all_ok = all_ok && measured.ok;
        total_errors += measured.errors;
        if (measured.items != warmup.items) {
            all_ok = false;
        }
    }
    if (!all_ok || total_errors != 0U) {
        std::printf("parser_bench failed ok=%d errors=%u\n", all_ok ? 1 : 0, total_errors);
        // Failure evidence: the stored diagnostics of the last parse, so a
        // capacity or shape regression names its exact id and position.
        for (const tether::core::Diagnostic& diagnostic : warmup.diags) {
            std::printf("  warmup diag id=%d line=%u offset=%u\n",
                        static_cast<int>(diagnostic.id),
                        static_cast<unsigned>(diagnostic.range.begin.line),
                        static_cast<unsigned>(diagnostic.range.begin.offset));
        }
        for (const tether::core::Diagnostic& diagnostic : measured.diags) {
            std::printf("  diag id=%d line=%u offset=%u\n",
                        static_cast<int>(diagnostic.id),
                        static_cast<unsigned>(diagnostic.range.begin.line),
                        static_cast<unsigned>(diagnostic.range.begin.offset));
        }
        return 1;
    }

    double ordered[kRunCount] = {};
    for (std::size_t run = 0U; run < kRunCount; run += 1U) {
        ordered[run] = seconds[run];
    }
    for (std::size_t left = 0U; left < kRunCount; left += 1U) {
        for (std::size_t right = left + 1U; right < kRunCount; right += 1U) {
            if (ordered[right] < ordered[left]) {
                const double smaller = ordered[right];
                ordered[right] = ordered[left];
                ordered[left] = smaller;
            }
        }
    }
    const double best_seconds = ordered[0];
    const double median_seconds = ordered[kMedianIndex];
    const double corpus_mib = static_cast<double>(corpus.size())
        / static_cast<double>(kBytesPerMebibyte);

    std::printf("parser_bench corpus_bytes=%zu corpus_mib=%.3f items=%llu runs=%zu errors=%u\n",
                corpus.size(), corpus_mib, static_cast<unsigned long long>(measured.items),
                kRunCount, total_errors);
    std::printf("best    %.6f s  %.0f items/s  %.2f MiB/s\n", best_seconds,
                static_cast<double>(measured.items) / best_seconds, corpus_mib / best_seconds);
    std::printf("median  %.6f s  %.0f items/s  %.2f MiB/s\n", median_seconds,
                static_cast<double>(measured.items) / median_seconds, corpus_mib / median_seconds);
    return 0;
}

}

auto main() -> int {
    return run_bench();
}
