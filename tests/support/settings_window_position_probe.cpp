#include <settings_window_position_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       settings_window_position_test_support::load_vectors(argv[1])) {
    std::cout << vector.name << '\t'
              << settings_window_position_test_support::run(vector) << '\n';
  }
  return 0;
}
