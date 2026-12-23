#include "native_string_compare_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       native_string_compare_test_support::load_vectors(argv[1])) {
    std::cout << "name=" << vector.name << " result="
              << native_string_compare_test_support::run(vector) << '\n';
  }
  return 0;
}
