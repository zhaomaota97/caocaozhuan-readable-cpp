#include "display_format_state_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors = display_format_state_test_support::load_vectors(argv[1]);
  for (const auto& vector : vectors) {
    std::cout << display_format_state_test_support::run(vector) << '\n';
  }
  return vectors.empty() ? 1 : 0;
}
