#include "action_record_delta_display_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       action_record_delta_display_test_support::load_vectors(argv[1])) {
    std::cout << action_record_delta_display_test_support::run(vector) << '\n';
  }
  return 0;
}
