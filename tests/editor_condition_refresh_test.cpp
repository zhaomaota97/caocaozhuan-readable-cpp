#include "support/editor_condition_refresh_fixture.hpp"

#include <cstddef>
#include <iostream>
#include <string>

namespace {

using editor_condition_refresh_test_support::hex32;

std::string expected_output(
    const editor_condition_refresh_test_support::Vector& vector) {
  std::string events = "predicate:result=" +
      hex32(vector.predicate_result) + ";";
  if (vector.predicate_result != 0U) {
    events += "store:object=004b3d08:value=00000006;";
    events += "refresh:object=004b4250;";
  }
  return "name=" + vector.name + " events=" + events;
}

}  // namespace

int main() {
  using namespace editor_condition_refresh_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/editor_condition_refresh.tsv");
  if (vectors.size() != 4U) return 4;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto expected = expected_output(vectors[index]);
    const auto actual = run(vectors[index]);
    if (actual == expected) continue;
    std::cerr << "mismatch at row " << index + 2U << '\n';
    std::cerr << "expected: " << expected << '\n';
    std::cerr << "actual:   " << actual << '\n';
    return 12;
  }
  return 0;
}
