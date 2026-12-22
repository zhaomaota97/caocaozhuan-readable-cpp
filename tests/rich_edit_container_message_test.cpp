#include "support/rich_edit_container_message_fixture.hpp"

#include <iostream>

int main() {
  using namespace rich_edit_container_message_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/rich_edit_container_message.tsv");
  if (vectors.empty()) return 2;
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "case=" << vector.name << "\nexpected=" << vector.expected
                << "\nactual=" << actual << '\n';
      return 1;
    }
  }
  return 0;
}
