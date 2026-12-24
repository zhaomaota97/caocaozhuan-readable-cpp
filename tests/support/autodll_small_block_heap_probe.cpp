#include "autodll_small_block_heap_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::cout << std::unitbuf;
  for (const auto& vector :
       autodll_small_block_heap_test_support::load_vectors(argv[1])) {
    std::cout << autodll_small_block_heap_test_support::run(vector) << '\n';
  }
  return 0;
}
