#include "fresh_game_session_fixture.hpp"

#include <exception>
#include <iostream>

int main() {
  try {
    const auto vectors = fresh_game_session_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/fresh_game_session.tsv");
    if (vectors.empty()) {
      std::cerr << "no fresh game session vectors\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto actual = fresh_game_session_test_support::run(vector);
      if (!vector.expected.empty() && actual != vector.expected) {
        std::cerr << "fresh game session mismatch: " << vector.name << '\n'
                  << "actual:   " << actual << '\n'
                  << "expected: " << vector.expected << '\n';
        return 1;
      }
    }
    std::cout << "PASS: " << vectors.size()
              << " fresh game session snapshots\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
