#include "support/unit_coordinate_label_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  using namespace unit_coordinate_label_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/unit_coordinate_label.tsv");
  if (vectors.size() != 16U) return 5;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run(vectors[index]);
    if (actual.find("events=record:") == std::string::npos ||
        actual.find(";length;") == std::string::npos) {
      std::cerr << "initial callback order mismatch at row " << index + 2U
                << '\n';
      return 12;
    }
    const bool zero = vectors[index].value == 0U;
    const bool drew = actual.find(";draw-value:") != std::string::npos;
    if (zero && drew) {
      std::cerr << "zero-value early exit mismatch at row " << index + 2U
                << '\n';
      return 13;
    }
    if (drew && actual.find("move-x:") == std::string::npos) {
      std::cerr << "text cursor sequence missing at row " << index + 2U
                << '\n';
      return 14;
    }
  }
  return 0;
}
