#include "map_cursor_position_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       map_cursor_position_test_support::load_vectors(argv[1])) {
    std::cout << map_cursor_position_test_support::format(
        vector, map_cursor_position_test_support::run(vector)) << '\n';
  }
  return 0;
}
