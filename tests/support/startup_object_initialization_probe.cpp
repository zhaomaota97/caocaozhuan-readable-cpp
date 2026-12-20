#include "startup_object_initialization_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       startup_object_initialization_test_support::load_vectors(argv[1])) {
    startup_object_initialization_test_support::Buffer buffer{};
    std::cout << startup_object_initialization_test_support::run(
        vector, buffer) << '\n';
  }
  return 0;
}
