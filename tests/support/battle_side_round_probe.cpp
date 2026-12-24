#include "battle_side_round_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) return 2;
  try {
    const std::string filter = argc == 3 ? argv[2] : std::string{};
    for (const auto& vector :
         battle_side_round_test_support::load_vectors(argv[1])) {
      if (!filter.empty() && vector.name != filter) continue;
      std::cout << battle_side_round_test_support::run(vector) << '\n';
      if (!filter.empty()) {
        std::cerr << vector.name << '='
                  << battle_side_round_test_support::context().events << '\n';
      }
    }
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
