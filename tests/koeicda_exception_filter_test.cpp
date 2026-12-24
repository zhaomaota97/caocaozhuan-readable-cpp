#include "support/koeicda_exception_filter_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  const auto vectors =
      koeicda_exception_filter_test_support::load_vectors(
          argc == 2 ? argv[1] :
          CAOCAO_SOURCE_DIR "/tests/vectors/koeicda_exception_filter.tsv");
  if (vectors.empty()) return 2;
  for (const auto& vector : vectors) {
    const auto actual = koeicda_exception_filter_test_support::run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << "\nactual:   " << actual
                << "\nexpected: " << vector.expected << '\n';
      return 1;
    }
  }
  if (koeicda_exception_filter_test_support::run_through_runtime_default(
          vectors.front()) != koeicda_exception_filter_test_support::run(
              vectors.front())) {
    return 3;
  }
  return 0;
}
