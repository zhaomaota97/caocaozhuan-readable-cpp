#include "memory_bitmap_helpers_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc < 2) return 2;
  try {
    const std::string requested_case = argc >= 3 ? argv[2] : "";
    for (const auto& vector :
         memory_bitmap_helpers_test_support::load_vectors(argv[1])) {
      if (!requested_case.empty() && vector.name != requested_case) continue;
      std::cout << memory_bitmap_helpers_test_support::run(vector) << '\n';
    }
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 3;
  }
}
