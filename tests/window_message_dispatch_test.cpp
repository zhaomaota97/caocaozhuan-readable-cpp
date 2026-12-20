#include "support/window_message_dispatch_fixture.hpp"

int main() {
  using namespace window_message_dispatch_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_message_dispatch.tsv");
  if (vectors.size() != 7U) return 10;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.empty()) return 11;
    if (output.find("name=" + vector.name) == std::string::npos) return 12;
  }
  return 0;
}
