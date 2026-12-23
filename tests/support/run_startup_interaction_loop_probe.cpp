#include <run_startup_interaction_loop_fixture.hpp>

#include <iostream>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       run_startup_interaction_loop_test_support::load_vectors(argv[1])) {
    std::cout << run_startup_interaction_loop_test_support::run(vector) << '\n';
  }
  return 0;
}
