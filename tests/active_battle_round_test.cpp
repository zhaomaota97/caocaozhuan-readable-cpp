#include "active_battle_round_fixture.hpp"

#include <exception>
#include <iostream>

int main() {
  try {
    const auto vectors = active_battle_round_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/active_battle_round.tsv");
    if (vectors.empty()) {
      std::cerr << "no active battle round vectors\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto actual = active_battle_round_test_support::run(vector);
      if (!vector.expected.empty() && actual != vector.expected) {
        std::cerr << "active battle round mismatch: " << vector.name << '\n'
                  << "actual:   " << actual << '\n'
                  << "expected: " << vector.expected << '\n';
        return 1;
      }
    }
    std::cout << "PASS: " << vectors.size()
              << " active battle round snapshots\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
