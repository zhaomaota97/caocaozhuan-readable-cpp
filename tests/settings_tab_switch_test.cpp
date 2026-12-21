#include "support/settings_tab_switch_fixture.hpp"

#include <string>

int main() {
  const auto vectors = settings_tab_switch_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/settings_tab_switch.tsv");
  if (vectors.size() != 6U) return 6;
  for (const auto& vector : vectors) {
    const auto output = settings_tab_switch_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" trace=") == std::string::npos ||
        output.find(" selected=") == std::string::npos) {
      return 7;
    }
  }
  return 0;
}
