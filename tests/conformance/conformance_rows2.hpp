// CEP:FILE: tests/conformance/conformance_rows2.hpp
// CEP:WHAT: Shared interface between the conformance translation units: the temp/file helpers lifted out of conformance_main.cpp's anonymous namespace and the second and third case tables defined in conformance_rows2.cpp and conformance_rows3.cpp.
// CEP:WHY: conformance_main.cpp reached its atomic-file line budget; the extra row files reuse the same helpers and the same table contract, so all need one header to link against.
// CEP:CLASS: CC
// CEP:STATUS: complete
// CEP:FAILURE: a link failure means a helper or a table drifted from this contract.
// CEP:ASSUMES: the helper definitions in conformance_main.cpp and the tables in the rows files match these declarations.
// CEP:COST: constant.
// CEP:EVIDENCE: the conformance binary links all tables and runs every row.

#pragma once

#include <string>

#include "../unit/test_case.hpp"

namespace conformance_helpers {

auto unique_temp_dir(const std::string& leaf) -> std::string;
auto drop_temp_tree(const std::string& path) -> void;
auto write_text_file(const std::string& path, const std::string& content) -> void;
auto read_text_file(const std::string& path) -> std::string;

} // namespace conformance_helpers

extern const tether::test::CheckCase kCheckCases2[];
extern const std::size_t kCheckCases2Count;
extern const tether::test::CheckCase kCheckCases3[];
extern const std::size_t kCheckCases3Count;
extern const tether::test::CheckCase kCheckCases4[];
extern const std::size_t kCheckCases4Count;
