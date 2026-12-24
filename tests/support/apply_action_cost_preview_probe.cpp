#include <apply_action_cost_preview_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       apply_action_cost_preview_test_support::load_vectors(argv[1])) {
    std::cout << apply_action_cost_preview_test_support::run(vector) << '\n';
  }
  return 0;
}
