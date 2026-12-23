#include <select_and_run_neighbor_action_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       select_and_run_neighbor_action_test_support::load_vectors(argv[1])) {
    std::cout
        << select_and_run_neighbor_action_test_support::run(vector) << '\n';
  }
  return 0;
}
