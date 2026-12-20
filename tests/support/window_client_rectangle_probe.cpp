#include "window_client_rectangle_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    for (const auto& vector :
         window_client_rectangle_test_support::load_vectors(argv[1])) {
      std::cout << window_client_rectangle_test_support::run(vector) << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 3;
  }
  return 0;
}
