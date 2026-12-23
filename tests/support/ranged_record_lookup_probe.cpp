#include "ranged_record_lookup_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors =
      ranged_record_lookup_test_support::load_vectors(argv[1]);
  if (vectors.empty()) return 3;
  for (const auto& vector : vectors) {
    std::cout << ranged_record_lookup_test_support::run(vector) << '\n';
  }
  return 0;
}
