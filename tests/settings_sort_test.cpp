#include "support/settings_sort_fixture.hpp"

#include <string>

int main() {
  const auto vectors = settings_sort_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/settings_sort.tsv");
  if (vectors.size() != 31U) return 31;
  for (const auto& vector : vectors) {
    const auto output = settings_sort_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" trace=") == std::string::npos ||
        output.find(" result=") == std::string::npos) {
      return 32;
    }
  }
  return 0;
}
