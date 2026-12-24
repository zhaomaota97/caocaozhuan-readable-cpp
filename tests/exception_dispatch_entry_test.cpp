#include "exception_dispatch_entry_fixture.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    const auto vectors =
        exception_dispatch_entry_test_support::load_vectors(argv[1]);
    if (vectors.empty()) return 3;
    for (const auto& vector : vectors) {
      (void)exception_dispatch_entry_test_support::run(vector);
    }
    std::cout << "PASS: " << vectors.size()
              << " exception dispatch-entry vectors execute\n";
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
