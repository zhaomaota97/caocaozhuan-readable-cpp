#include "support/state_stream_persistence_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  using namespace state_stream_persistence_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/state_stream_persistence.tsv");
  if (vectors.size() != 4U) return 5;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run(vectors[index]);
    if (actual.find("save:update=0000000e;write=00000000:00001703;"
                    "update=00000000;") == std::string::npos) {
      std::cerr << "save call order mismatch at row " << index + 2U << '\n';
      return 12;
    }
    if (actual.find("load:update=0000000e;read=00000000:00005000;"
                    "update=00000000;") ==
        std::string::npos) {
      std::cerr << "load call order mismatch at row " << index + 2U << '\n';
      return 13;
    }
    if (actual.find(";stream=") == std::string::npos ||
        actual.find(";classes=") == std::string::npos) {
      std::cerr << "snapshot missing at row " << index + 2U << '\n';
      return 14;
    }
  }
  return 0;
}
