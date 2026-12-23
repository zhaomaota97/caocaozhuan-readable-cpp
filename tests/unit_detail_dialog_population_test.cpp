#include "support/unit_detail_dialog_population_fixture.hpp"

#include <exception>
#include <iostream>

int main() {
  try {
    const auto vectors =
        unit_detail_dialog_population_test_support::load_vectors(
            CAOCAO_SOURCE_DIR
            "/tests/vectors/unit_detail_dialog_population.tsv");
    if (vectors.empty()) return 1;
    for (const auto& vector : vectors) {
      const auto actual =
          unit_detail_dialog_population_test_support::run(vector);
      if (actual.rfind(vector.name + '|', 0U) != 0U) return 1;
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
