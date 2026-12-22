#include "pause_transition_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector :
         pause_transition_test_support::load_vectors(argv[1])) {
      std::cout << pause_transition_test_support::run_direct(vector) << '\n';
      std::cout << pause_transition_test_support::run_transition(vector) << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
