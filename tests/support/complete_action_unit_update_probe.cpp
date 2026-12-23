#include <complete_action_unit_update_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       complete_action_unit_update_test_support::load_vectors(argv[1])) {
    std::cout << complete_action_unit_update_test_support::run(vector) << '\n';
  }
  return 0;
}
