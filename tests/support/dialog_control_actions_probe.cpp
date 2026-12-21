#include "dialog_control_actions_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       dialog_control_actions_test_support::load_vectors(argv[1])) {
    std::cout << dialog_control_actions_test_support::run(vector) << '\n';
  }
  return 0;
}
