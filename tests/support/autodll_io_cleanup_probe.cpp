#include "autodll_io_cleanup_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::cout << std::unitbuf;
  try {
    for (const auto& vector :
         autodll_io_cleanup_test_support::load_vectors(argv[1])) {
      std::cout << autodll_io_cleanup_test_support::run(vector) << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << "probe failure: " << error.what() << '\n';
    return 1;
  }
  return 0;
}
