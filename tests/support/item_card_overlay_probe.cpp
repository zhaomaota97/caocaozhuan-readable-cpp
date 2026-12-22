#include "item_card_overlay_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector :
         item_card_overlay_test_support::load_vectors(argv[1])) {
      std::cout << item_card_overlay_test_support::run(vector) << '\n';
      std::cout << item_card_overlay_test_support::run_offset(vector) << '\n';
      std::cout << item_card_overlay_test_support::run_focus(vector) << '\n';
      std::cout << item_card_overlay_test_support::run_restore(vector) << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
