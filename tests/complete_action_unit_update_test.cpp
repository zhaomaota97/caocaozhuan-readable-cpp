#include <complete_action_unit_update_fixture.hpp>

#include <cstdlib>
#include <string>

#ifndef CAOCAO_SOURCE_DIR
#error CAOCAO_SOURCE_DIR must name the source tree
#endif

int main() {
  const auto vectors = complete_action_unit_update_test_support::load_vectors(
      std::string(CAOCAO_SOURCE_DIR) +
      "/tests/vectors/complete_action_unit_update.tsv");
  if (vectors.size() < 12U) std::exit(1);
  for (const auto& vector : vectors) {
    const auto output = complete_action_unit_update_test_support::run(vector);
    if (output.find("name=" + vector.name) != 0U) std::exit(1);
  }
}
