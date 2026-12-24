#include "support/koeicda_stack_overflow_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace koeicda_stack_overflow_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 10U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 3;
  }
  const auto mode_one = run(vectors[2]);
  if (mode_one.find("protect:target;4096:1;") == std::string::npos) {
    std::cerr << mode_one << '\n';
    return 4;
  }
  const auto between = run(vectors[8]);
  if (between.find("alloc:base;4096:4096:4;"
                   "protect:base;4096:260;") == std::string::npos) {
    std::cerr << between << '\n';
    return 5;
  }
  return 0;
}
