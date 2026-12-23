#include "unit_detail_dialog_population_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 1;
  for (const auto& vector :
       unit_detail_dialog_population_test_support::load_vectors(argv[1])) {
    std::cout << unit_detail_dialog_population_test_support::run(vector)
              << '\n';
  }
  return 0;
}
