#include "support/action_record_order_fixture.hpp"

int main() {
  using namespace action_record_order_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_record_order.tsv");
  if (vectors.size() != 5U) return 10;
  for (const auto& vector : vectors) {
    if (run(vector) != expected(vector)) return 11;
  }
  return 0;
}
