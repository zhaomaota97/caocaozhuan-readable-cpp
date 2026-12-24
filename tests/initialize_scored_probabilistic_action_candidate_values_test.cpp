#include <initialize_scored_probabilistic_action_candidate_values_fixture.hpp>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace
      initialize_scored_probabilistic_action_candidate_values_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.empty()) return 10;
  for (const auto& vector : vectors) {
    if (run(vector).empty()) return 11;
  }
  return 0;
}
