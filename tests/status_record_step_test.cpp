#include "support/status_record_step_fixture.hpp"

int main() {
  using namespace status_record_step_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/status_record_step.tsv");
  if (vectors.size() != 7U) return 10;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    const auto returned = vector.expected_return
        ? " returned=1 " : " returned=0 ";
    if (output.find(returned) == std::string::npos) return 11;
    if (output.find(" pointer=1 ") == std::string::npos) return 12;
  }
  return 0;
}
