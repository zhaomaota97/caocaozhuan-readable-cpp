#include "action_value_record_draw_fixture.hpp"

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       action_value_record_draw_test_support::load_vectors(argv[1])) {
    std::cout << action_value_record_draw_test_support::run_vector(vector)
              << '\n';
  }
  return 0;
}
