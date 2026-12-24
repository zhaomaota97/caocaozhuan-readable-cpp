#include "support/autodll_small_block_heap_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       autodll_small_block_heap_test_support::load_vectors(argv[1])) {
    const auto actual = autodll_small_block_heap_test_support::run(vector);
    if (!vector.expected.empty() && actual != vector.expected) {
      std::cerr << "expected:\n" << vector.expected << "\nactual:\n"
                << actual << '\n';
      return 1;
    }
  }
  std::cout << "AutoDLL small-block heap tests passed\n";
  return 0;
}
