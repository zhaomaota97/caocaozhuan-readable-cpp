#include "support/render_frame_counter_fixture.hpp"

#include <string>

int main() {
  const auto vectors = render_frame_counter_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/render_frame_counter.tsv");
  if (vectors.size() != 5U) return 10;
  for (const auto& vector : vectors) {
    const auto output = render_frame_counter_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" lock=") == std::string::npos ||
        output.find(" trace=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
