#include "support/unit_status_transfer_fixture.hpp"

int main() {
  using namespace unit_status_transfer_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/unit_status_transfer.tsv");
  if (vectors.size() != 6U) return 10;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.find("name=" + vector.name + " returned=") != 0U) return 11;
    const auto returned = vector.expected_return ? " returned=1 " :
                                                  " returned=0 ";
    if (output.find(returned) == std::string::npos) return 12;
  }
  return 0;
}
