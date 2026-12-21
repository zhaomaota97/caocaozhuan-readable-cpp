#include "rich_edit_modal_layout_fixture.hpp"

#include <iostream>
#include <exception>

int main(int argc, char** argv) {
  try {
    if (argc != 2) return 2;
    for (const auto& vector :
         rich_edit_modal_layout_test_support::load_vectors(argv[1])) {
      std::cerr << "running " << vector.name << '\n';
      std::cout << rich_edit_modal_layout_test_support::run(vector) << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 3;
  }
  return 0;
}
