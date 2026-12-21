#include "support/campaign_transition_tiles_fixture.hpp"

int main() {
  using namespace campaign_transition_tiles_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/campaign_transition_tiles.tsv");
  if (vectors.size() != 6U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (row.find("name=" + vector.name + " buffer=") != 0U) return 11;
    if (row.find(":x=") == std::string::npos ||
        row.find(":width=00000001") == std::string::npos) {
      return 12;
    }
  }
  return 0;
}
