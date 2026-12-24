#include <initialize_same_side_action_candidates_fixture.hpp>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace initialize_same_side_action_candidates_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.empty()) return 10;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.empty()) return 11;
  }
  return 0;
}
