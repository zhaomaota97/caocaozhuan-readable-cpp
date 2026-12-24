#include <prepare_action_choice_presentation_fixture.hpp>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace prepare_action_choice_presentation_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.empty()) return 10;
  for (const auto& vector : vectors) {
    if (run(vector).empty()) return 11;
  }
  return 0;
}
