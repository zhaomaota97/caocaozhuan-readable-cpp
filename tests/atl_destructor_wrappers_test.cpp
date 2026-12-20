#include "support/atl_destructor_wrappers_fixture.hpp"

#include <string>

int main() {
  using namespace atl_destructor_wrappers_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/atl_destructor_wrappers.tsv");
  if (vectors.size() != 6U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (row.find(" events=") == std::string::npos) return 11;
    const auto expected = vector.operation == 0x00475880U ? "base=" : "small=";
    if (row.find(expected) == std::string::npos) return 12;
  }
  return 0;
}
