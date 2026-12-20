#include "support/native_window_procedures_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const std::string& fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace native_window_procedures_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/native_window_procedures.tsv");
    if (vectors.size() != 28U) return 10;
    std::uint32_t previous = 0;
    for (const auto& vector : vectors) {
      const auto row = run(vector);
      const auto expected = vector.message == 0x111U
          ? vector.default_result
          : vector.game_result;
      if (!has(row, "ret=" + hex32(expected))) return 11;
      if (vector.message == 0x111U) {
        if (!has(row, "trace=default=") ||
            has(row, "trace=game=")) return 12;
      } else if (!has(row, "trace=game=") ||
                 has(row, "trace=default=")) {
        return 13;
      }
      if (previous != 0U && vector.operation < previous) return 13;
      previous = vector.operation;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
