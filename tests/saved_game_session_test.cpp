#include "saved_game_session_fixture.hpp"

#include <exception>
#include <iostream>

int main() {
  try {
    const auto vectors = saved_game_session_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/saved_game_session.tsv");
    if (vectors.empty()) {
      std::cerr << "no saved game session vectors\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto actual = saved_game_session_test_support::run(vector);
      if (!vector.expected.empty() && actual != vector.expected) {
        std::cerr << "saved game session mismatch: " << vector.name << '\n'
                  << "actual:   " << actual << '\n'
                  << "expected: " << vector.expected << '\n';
        return 1;
      }
    }
    std::cout << "PASS: " << vectors.size()
              << " saved game session snapshots\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
