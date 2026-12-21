#include "configuration_window_selection_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       configuration_window_selection_test_support::load_vectors(argv[1])) {
    std::cout << configuration_window_selection_test_support::run(vector)
              << '\n';
  }
  return 0;
}
