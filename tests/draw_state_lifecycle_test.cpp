#include "support/draw_state_lifecycle_fixture.hpp"

#include <string>

int main() {
  using namespace draw_state_lifecycle_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/draw_state_lifecycle.tsv");
  if (vectors.size() != 11U) return 10;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.find("name=" + vector.name + " result=void") ==
        std::string::npos) {
      return 11;
    }
    if (vector.operation == 0x0046E377U &&
        output.find("root=004865e0") == std::string::npos) {
      return 12;
    }
    if (vector.operation == 0x0046E749U &&
        output.find("free-child:") != std::string::npos) {
      return 13;
    }
  }
  return 0;
}
