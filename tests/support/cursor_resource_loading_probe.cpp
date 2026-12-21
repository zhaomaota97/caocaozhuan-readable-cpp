#include "cursor_resource_loading_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       cursor_resource_loading_test_support::load_vectors(argv[1])) {
    std::cout << cursor_resource_loading_test_support::run(vector) << '\n';
  }
  return 0;
}
