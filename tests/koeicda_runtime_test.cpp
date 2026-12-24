#include "support/koeicda_runtime_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  using namespace koeicda_runtime_test_support;
  const auto vectors = load_vectors(
      std::string(CAOCAO_SOURCE_DIR) + "/tests/vectors/koeicda_runtime.tsv");
  if (vectors.empty()) return 2;
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << std::endl;
      std::cerr << "actual: " << actual << std::endl;
      std::cerr << "expected: " << vector.expected << std::endl;
      return 1;
    }
  }
  std::cout << "Koeicda runtime wrapper tests passed" << std::endl;
  return 0;
}
