#include "autodll_environment_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      autodll_environment_test_support::load_process_vectors(argv[1]);
  for (const auto& vector : vectors) {
    std::cout << autodll_environment_test_support::run(vector) << '\n';
  }
  return vectors.empty() ? 1 : 0;
}
