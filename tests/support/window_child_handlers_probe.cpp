#include "window_child_handlers_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       window_child_handlers_test_support::load_vectors(argv[1])) {
    std::cout << window_child_handlers_test_support::run(vector) << '\n';
  }
  return 0;
}
