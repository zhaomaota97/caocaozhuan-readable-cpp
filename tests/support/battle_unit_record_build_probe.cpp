#include <battle_unit_record_build_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 1;
  for (const auto& vector :
       battle_unit_record_build_test_support::load_vectors(argv[1])) {
    std::cout << battle_unit_record_build_test_support::run(vector) << '\n';
  }
  return 0;
}
