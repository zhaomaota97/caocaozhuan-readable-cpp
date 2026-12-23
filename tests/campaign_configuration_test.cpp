#include "support/campaign_configuration_fixture.hpp"

#include <iostream>

int main() {
  using namespace campaign_configuration_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/campaign_configuration.tsv");
  if (vectors.empty()) {
    std::cerr << "FAILED: campaign configuration vector file is empty\n";
    return 1;
  }
  for (const auto& vector : vectors) {
    const auto result = run(vector);
    if (result.value != vector.expected_result ||
        result.scalars != vector.expected_scalars) {
      std::cerr << "FAILED: " << vector.name << "\nC++:    "
                << result.line << "\nexpected result: "
                << vector.expected_result << "\nexpected scalars: "
                << vector.expected_scalars << '\n';
      return 1;
    }
  }
  std::cout << "Campaign configuration tests passed\n";
  return 0;
}
