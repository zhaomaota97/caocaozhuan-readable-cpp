#include "support/startup_splash_fixture.hpp"

#include <string>

int main() {
  using namespace startup_splash_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_splash.tsv");
  if (vectors.size() != 14U) return 14;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.find("name=" + vector.name) == std::string::npos) return 15;
    if (output.find(" trace=") == std::string::npos) return 16;
  }
  return 0;
}
