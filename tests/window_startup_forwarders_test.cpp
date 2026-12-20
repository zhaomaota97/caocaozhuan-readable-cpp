#include "support/window_startup_forwarders_fixture.hpp"

#include <string>

namespace {

bool has(const std::string& row, const std::string& fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace window_startup_forwarders_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_startup_forwarders.tsv");
  if (vectors.size() != 20U) return 10;
  std::uint32_t previous = 0;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (previous != 0U && vector.operation < previous) return 11;
    previous = vector.operation;
    if (vector.operation == 0x00403147U) {
      if (!has(row, "state=fixed:sound=" +
                       hex32(vector.object_byte + 100U))) return 12;
      if (!has(row, ":restart=00000001;")) return 13;
    } else if (vector.operation == 0x0044F840U) {
      if (!has(row, "copy=object=self:index=00000005:value=" +
                       hex32(vector.value) + ":count=00000004;")) return 14;
    } else if (vector.operation == 0x0044F880U) {
      if (!has(row, "copy=object=self:index=00000006:value=" +
                       hex32(vector.value) + ":count=00000004;")) return 15;
    } else if (vector.operation == 0x004519E6U) {
      if (!has(row, "capture=x=" + hex32(vector.x) +
                       ":y=" + hex32(vector.y) +
                       ":width=" + hex32(vector.width) +
                       ":height=" + hex32(vector.height) +
                       ":bitmap=self;")) return 16;
    } else if (vector.operation == 0x0045F85FU) {
      if (!has(row, "trace=reset=fixed;")) return 17;
    } else if (vector.operation == 0x0045F850U) {
      if (!has(row, "trace=reset=fixed;register=0045f880;")) return 18;
    } else {
      return 19;
    }
  }
  return 0;
}
