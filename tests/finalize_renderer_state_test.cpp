#include <support/finalize_renderer_state_fixture.hpp>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace finalize_renderer_state_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 6U) return 10;
  for (const auto& vector : vectors) {
    if (run(vector) != vector.expected) return 20;
  }
  return 0;
}
