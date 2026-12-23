#include "support/battle_unit_selection_fixture.hpp"

#include <exception>
#include <iostream>

int main() {
  try {
    using namespace battle_unit_selection_test_support;
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/battle_unit_selection.tsv");
    if (vectors.size() != 10U) return 10;
    for (const auto& vector : vectors) {
      const auto actual = run(vector);
      if (actual.rfind(vector.name + '|', 0U) != 0U) return 11;
    }

    const auto none = run(vectors[0]);
    if (none.find("result=00000001") == std::string::npos ||
        none.find("menu=00000000;") == std::string::npos) return 12;

    const auto reset = run(vectors[1]);
    if (reset.find("result=00000000") == std::string::npos ||
        reset.find(";trigger=00000000;") == std::string::npos ||
        reset.find("focus=004b4250:00000000;") == std::string::npos) return 13;

    const auto wrap = run(vectors[2]);
    if (wrap.find(";trigger=00000000;") == std::string::npos ||
        wrap.find("focus=004b4250:00000022;") == std::string::npos) return 14;

    const auto chain = run(vectors[9]);
    if (chain.find("bits=+000000fc:00000008:00000000;") ==
            std::string::npos ||
        chain.find("focus=004b4250:00000007;") == std::string::npos) {
      return 15;
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
