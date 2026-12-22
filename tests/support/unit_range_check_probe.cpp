#include <unit_range_check_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector : unit_range_check_test_support::load_vectors(
           argv[1])) {
    std::cout << unit_range_check_test_support::run(vector) << '\n';
  }
  return 0;
}
