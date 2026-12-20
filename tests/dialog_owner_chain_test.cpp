#include "support/dialog_owner_chain_fixture.hpp"

#include <string>

int main() {
  const auto vectors = dialog_owner_chain_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_owner_chain.tsv");
  if (vectors.size() != 10U) return 10;
  for (const auto& vector : vectors) {
    const auto output = dialog_owner_chain_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" result=") == std::string::npos ||
        output.find(" value=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
