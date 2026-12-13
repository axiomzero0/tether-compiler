// CEP:FILE: tests/conformance/conformance_rows2.hpp
// CEP:WHAT: Shared interface between the two conformance translation units: the temp/file helpers lifted out of conformance_main.cpp's anonymous namespace and the second case table defined in conformance_rows2.cpp.
// CEP:WHY: conformance_main.cpp reached its atomic-file line budget; the second row file reuses the same helpers and the same table contract, so both need one header to link against.
// CEP:CLASS: CC
// CEP:STATUS: complete
// CEP:FAILURE: a link failure means a helper or the table drifted from this contract.
// CEP:ASSUMES: the helper definitions in conformance_main.cpp and the table in conformance_rows2.cpp match these declarations.
// CEP:COST: constant.
// CEP:EVIDENCE: the conformance binary links both tables and runs every row.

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
