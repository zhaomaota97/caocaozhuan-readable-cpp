#include "action_class_row_render_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace action_class_row_render_test_support;
  for (const auto& vector : load_vectors(argv[1])) {
    std::cout << run(vector) << '\n';
  }
  return 0;
}
