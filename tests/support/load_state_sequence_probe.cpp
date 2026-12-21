#include "load_state_sequence_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       load_state_sequence_test_support::load_vectors(argv[1])) {
    std::cout << load_state_sequence_test_support::run(vector) << '\n';
  }
  return 0;
}
