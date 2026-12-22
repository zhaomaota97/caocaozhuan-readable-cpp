#include <action_unit_facing_update_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       action_unit_facing_update_test_support::load_vectors(argv[1])) {
    std::cout << action_unit_facing_update_test_support::run(vector) << '\n';
  }
  return 0;
}
