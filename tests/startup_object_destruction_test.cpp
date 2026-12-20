#include "support/startup_object_destruction_fixture.hpp"

#include <string>

int main() {
  using namespace startup_object_destruction_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_object_destruction.tsv");
  if (vectors.size() != 8U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (row.find("result=" + hex32(vector.second_result)) == std::string::npos) {
      return 11;
    }
    if (vector.operation == 0x0040133EU) {
      if (row.find("events=method=004016ab:object=00492788;"
                   "method=0042b510;") == std::string::npos) return 12;
    } else if (vector.operation == 0x00403650U) {
      if (row.find("events=method=004025ae:object=00492788:flag=00000001;"
                   "method=00418f49:offset=00000008;") == std::string::npos) {
        return 13;
      }
    } else {
      return 14;
    }
  }
  return 0;
}
