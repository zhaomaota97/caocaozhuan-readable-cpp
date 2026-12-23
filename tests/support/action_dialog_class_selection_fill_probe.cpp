#include "action_dialog_class_selection_fill_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector :
         action_dialog_class_selection_fill_test_support::load_vectors(argv[1])) {
      std::cout << action_dialog_class_selection_fill_test_support::run(vector)
                << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
