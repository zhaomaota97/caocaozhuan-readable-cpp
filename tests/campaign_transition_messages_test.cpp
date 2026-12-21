#include "support/campaign_transition_messages_fixture.hpp"

int main() {
  using namespace campaign_transition_messages_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/campaign_transition_messages.tsv");
  if (vectors.size() != 6U) return 10;
  for (const auto& vector : vectors) {
    if (run(vector) != expected(vector)) return 11;
  }
  return 0;
}
