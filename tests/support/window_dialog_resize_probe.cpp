#include "window_dialog_resize_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) return 2;
  try {
    for (const auto& vector :
         window_dialog_resize_test_support::load_vectors(argv[1])) {
      if (argc == 3 && vector.name != argv[2]) continue;
      std::cout << window_dialog_resize_test_support::run(vector) << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
