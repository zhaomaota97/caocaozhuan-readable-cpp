#include "environment_argument_table_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector : environment_argument_table_test_support::load_vectors(
           argv[1])) {
    std::cout << environment_argument_table_test_support::run(vector) << '\n';
  }
  return 0;
}
