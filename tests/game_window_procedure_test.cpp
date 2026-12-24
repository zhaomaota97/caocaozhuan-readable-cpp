#include <game_window_procedure_fixture.hpp>

#include <iostream>

int main() {
  using namespace game_window_procedure_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/game_window_procedure.tsv");
  if (vectors.size() != 28U) {
    std::cerr << "FAILED: expected twenty-eight game-window vectors\n";
    return 1;
  }
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (!vector.expected.empty() && actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << "\nC++:    " << actual
                << "\nexpected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "Game main-window procedure tests passed\n";
  return 0;
}
