#include "support/status_record_stream_fixture.hpp"

int main() {
  using namespace status_record_stream_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/status_record_stream.tsv");
  if (vectors.size() != 10U) return 10;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.find(" kind=" + vector.expected_kind + " ") ==
        std::string::npos) {
      return 11;
    }
  }
  return 0;
}
