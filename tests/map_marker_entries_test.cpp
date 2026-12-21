#include "support/map_marker_entries_fixture.hpp"

#include <string>

namespace {

const map_marker_entries_test_support::Vector* find(
    const std::vector<map_marker_entries_test_support::Vector>& vectors,
    const std::string& name) {
  for (const auto& vector : vectors) if (vector.name == name) return &vector;
  return nullptr;
}

}  // namespace

int main() {
  const auto vectors = map_marker_entries_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/map_marker_entries.tsv");
  if (vectors.size() != 12U) return 10;
  const auto* const set = find(vectors, "set-pattern01");
  const auto* const disabled = find(vectors, "set-pattern-ff");
  const auto* const unit = find(vectors, "unit-valid");
  const auto* const none = find(vectors, "unit-ff");
  if (set == nullptr || disabled == nullptr || unit == nullptr ||
      none == nullptr) {
    return 11;
  }

  if (map_marker_entries_test_support::run(*set) !=
      "set-pattern01\t01\tclear,outline:1:3:4:1,") {
    return 12;
  }
  if (map_marker_entries_test_support::run(*disabled) !=
      "set-pattern-ff\tFF\tclear,") {
    return 13;
  }
  if (map_marker_entries_test_support::run(*unit) !=
      "unit-valid\t00\tclear,unit:0,cell:2:3,") {
    return 14;
  }
  if (map_marker_entries_test_support::run(*none) !=
      "unit-ff\tFF\tclear,") {
    return 15;
  }
  return 0;
}
