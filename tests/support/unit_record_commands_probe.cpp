#include "unit_record_commands_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    const auto vectors =
        unit_record_commands_test_support::load_vectors(argv[1]);
    for (const auto& vector : vectors) {
      std::cout << unit_record_commands_test_support::run(vector) << '\n';
    }
  } catch (const std::exception&) {
    return 1;
  }
  return 0;
}
