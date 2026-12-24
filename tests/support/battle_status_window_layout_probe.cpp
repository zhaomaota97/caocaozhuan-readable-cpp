#include <battle_status_window_layout_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 1;
  const auto vectors =
      battle_status_window_layout_test_support::load_vectors(argv[1]);
  for (const auto& vector : vectors) {
    std::cout << battle_status_window_layout_test_support::run(vector) << '\n';
  }
  return 0;
}
