#include <initialize_selected_action_display_fixture.hpp>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace initialize_selected_action_display_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.empty()) return 10;
  for (const auto& vector : vectors) {
    if (run(vector).empty()) return 11;
  }
  return 0;
}
