#include "class_action_dialog_initialization_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector :
         class_action_dialog_initialization_test_support::load_vectors(
             argv[1])) {
      std::cout
          << class_action_dialog_initialization_test_support::run(vector)
          << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
