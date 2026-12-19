#include "support/action_search_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  const auto vectors = action_search_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_search.tsv");
  if (vectors.size() < 20U) return 1;
  for (const auto& vector : vectors) {
    const auto output = action_search_test_support::run(vector);
    const auto expected = " result=" +
        action_search_test_support::detail::hex8(vector.expected);
    if (output.find(expected) == std::string::npos) {
      std::cerr << output << '\n';
      return 1;
    }
  }
  return 0;
}
