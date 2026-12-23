#include "ansi_string_case_mapping_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       ansi_string_case_mapping_test_support::load_vectors(argv[1])) {
    std::cout << ansi_string_case_mapping_test_support::run(vector) << '\n';
  }
  return 0;
}
