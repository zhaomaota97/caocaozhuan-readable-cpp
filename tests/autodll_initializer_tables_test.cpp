#include "support/autodll_initializer_tables_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_initializer_tables_test_support;
  for (const auto& vector : load_vectors(argv[1])) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << '\n';
      std::cerr << "actual: " << actual << '\n';
      std::cerr << "expected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "AutoDLL initializer table tests passed\n";
  return 0;
}
