#include "support/window_class_registration_fixture.hpp"

#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const std::string& fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace window_class_registration_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/window_class_registration.tsv");
    if (vectors.size() != 34U) return 10;
    std::uint32_t previous = 0;
    for (const auto& vector : vectors) {
      const auto row = run(vector);
      if (!has(row, "ret=" + hex32(vector.atom_result & 0xffffU))) return 11;
      if (!has(row, "class=")) return 12;
      if ((vector.operation == 0x0045FC90U) != has(row, "icon=")) return 13;
      if ((vector.operation >= 0x0045FF11U &&
           vector.operation <= 0x0045FF71U) && has(row, "cursor=")) return 14;
      if ((vector.operation >= 0x004600A3U &&
           vector.operation <= 0x00460163U) && has(row, "cursor=")) return 15;
      if (previous != 0U && vector.operation < previous) return 16;
      previous = vector.operation;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
