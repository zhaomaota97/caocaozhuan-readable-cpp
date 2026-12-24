#include <game_window_procedure_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 1;
  const auto vectors =
      game_window_procedure_test_support::load_vectors(argv[1]);
  for (const auto& vector : vectors) {
    std::cout << game_window_procedure_test_support::run(vector) << '\n';
  }
  return 0;
}
