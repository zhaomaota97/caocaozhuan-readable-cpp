#include "support/composite_constructors_fixture.hpp"

#include <string>

int main() {
  using namespace composite_constructors_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/composite_constructors.tsv");
  if (vectors.size() != 14U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (vector.operation < 0x00472B80U &&
        row.find(" result=object object=") == std::string::npos) {
      return 11;
    }
    if (vector.operation == 0x00472B80U &&
        row.find(" events=windows=00000024;cleanup=0000000c;") ==
            std::string::npos) {
      return 12;
    }
    if (vector.operation == 0x00472DE0U &&
        row.find(" events=small=00000e8c;windows=00000db4;"
                 "windows=0000005c;base=00000000;") ==
            std::string::npos) {
      return 13;
    }
  }
  return 0;
}
