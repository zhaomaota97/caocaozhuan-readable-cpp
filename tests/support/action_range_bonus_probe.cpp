#include <action_range_bonus_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (auto& vector : action_range_bonus_test_support::load_vectors(argv[1])) {
    std::cout << action_range_bonus_test_support::run(vector) << '\n';
  }
  return 0;
}
