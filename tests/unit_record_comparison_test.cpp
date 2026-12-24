#include <unit_record_comparison_fixture.hpp>

#include <iostream>

int main() {
  using namespace unit_record_comparison_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/unit_record_comparison.tsv");
  if (vectors.size() != 29U) {
    std::cerr << "FAILED: expected twenty-nine comparison vectors\n";
    return 1;
  }
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << "\nC++:    " << actual
                << "\nexpected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "Unit-record comparison tests passed\n";
  return 0;
}
