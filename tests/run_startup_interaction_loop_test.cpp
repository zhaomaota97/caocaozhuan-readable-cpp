#include <run_startup_interaction_loop_fixture.hpp>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace run_startup_interaction_loop_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 14U) return 10;
  for (const auto& vector : vectors) {
    if (run(vector).empty()) return 11;
  }
  return 0;
}
