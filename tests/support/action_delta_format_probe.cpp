#include "action_delta_format_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       action_delta_format_test_support::load_vectors(argv[1])) {
    std::cout << action_delta_format_test_support::snapshot(vector) << '\n';
  }
  return 0;
}
