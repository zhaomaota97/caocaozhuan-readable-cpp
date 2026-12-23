#include "support/action_unit_commit_command_fixture.hpp"

#include <iostream>

int main() {
  using namespace action_unit_commit_command_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_unit_commit_command.tsv");
  if (vectors.empty()) return 2;
  std::uint32_t hash = 0x811c9dc5U;
  for (const auto& vector : vectors) {
    auto actual = run(vector) + '\n';
    if (!vector.expected.empty() && actual != vector.expected) {
      std::cerr << "expected=" << vector.expected << "\nactual=" << actual
                << '\n';
      return 1;
    }
    for (const auto value : actual) {
      hash = (hash ^ static_cast<unsigned char>(value)) * 0x01000193U;
    }
  }
  if (hash != 0xaca7c46aU) {
    std::cerr << "snapshot hash mismatch: " << std::hex << hash << '\n';
    return 1;
  }
  return 0;
}
