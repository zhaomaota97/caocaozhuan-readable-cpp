#include <action_dialog_value_initialization_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       action_dialog_value_initialization_test_support::load_vectors(argv[1])) {
    std::cout << action_dialog_value_initialization_test_support::run(vector)
              << '\n';
  }
  return 0;
}
