#include "support/autodll_stack_overflow_fixture.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_stack_overflow_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 10U) return 3;
  const auto mode_one = run(vectors[2]);
  if (mode_one.find("protect:target;4096:1;") == std::string::npos) return 4;
  const auto between = run(vectors[8]);
  if (between.find("alloc:base;4096:4096:4;"
                   "protect:base;4096:260;") == std::string::npos) return 5;
  std::cout << "AutoDLL stack overflow tests passed\n";
  return 0;
}
