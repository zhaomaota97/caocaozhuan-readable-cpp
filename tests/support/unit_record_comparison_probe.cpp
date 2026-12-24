#include <unit_record_comparison_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 1;
  const auto vectors =
      unit_record_comparison_test_support::load_vectors(argv[1]);
  for (const auto& vector : vectors) {
    std::cout << unit_record_comparison_test_support::trace(vector) << '\n';
  }
  return 0;
}
