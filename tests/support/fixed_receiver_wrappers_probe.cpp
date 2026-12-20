#include "fixed_receiver_wrappers_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       fixed_receiver_wrappers_test_support::load_vectors(argv[1])) {
    std::cout << fixed_receiver_wrappers_test_support::run(vector) << '\n';
  }
  return 0;
}
