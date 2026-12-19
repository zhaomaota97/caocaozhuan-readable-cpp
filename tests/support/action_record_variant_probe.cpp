#include "action_record_variant_fixture.hpp"

#include <iostream>
#include <stdexcept>

int main(int argc, char** argv) {
  if (argc != 2) throw std::runtime_error("expected vector path");
  for (const auto& vector :
       action_record_variant_test_support::load_vectors(argv[1])) {
    std::cout << action_record_variant_test_support::run(vector) << '\n';
  }
  return 0;
}
