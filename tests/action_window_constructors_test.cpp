#include "support/action_window_constructors_fixture.hpp"

#include <string>

int main() {
  using namespace action_window_constructors_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_window_constructors.tsv");
  if (vectors.size() != 15U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (vector.operation == 0x00473080U &&
        row.find(" events=send=window:004c1000,message:") ==
            std::string::npos) {
      return 11;
    }
    if (vector.operation == 0x00475850U &&
        row.find(" count=00000001 result=object ") == std::string::npos) {
      return 12;
    }
    if (vector.operation == 0x00475620U &&
        row.find(" count=00000005 result=object ") == std::string::npos) {
      return 13;
    }
    if ((vector.operation == 0x00475700U ||
         vector.operation == 0x004757b0U) &&
        row.find(" count=00000032 result=object ") == std::string::npos) {
      return 14;
    }
  }
  return 0;
}
