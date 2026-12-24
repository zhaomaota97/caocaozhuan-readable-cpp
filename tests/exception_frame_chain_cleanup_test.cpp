#include "exception_frame_chain_cleanup_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    const auto vectors =
        exception_frame_chain_cleanup_test_support::load_vectors(argv[1]);
    if (vectors.empty()) return 3;
    for (const auto& vector : vectors) {
      (void)exception_frame_chain_cleanup_test_support::run(vector);
    }
    std::cout << "PASS: " << vectors.size()
              << " exception frame chain vectors execute\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
