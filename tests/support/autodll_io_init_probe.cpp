#include "autodll_io_init_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::cout << std::unitbuf;
  for (const auto& vector :
       autodll_io_init_test_support::load_vectors(argv[1])) {
    std::cout << autodll_io_init_test_support::run(vector) << '\n';
  }
  return 0;
}
