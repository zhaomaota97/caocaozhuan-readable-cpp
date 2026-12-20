#include "support/scene_resource_loading_fixture.hpp"

#include <cstdint>
#include <string>

namespace {

using scene_resource_loading_test_support::Buffer;
using scene_resource_loading_test_support::load_u32;

int expected_result(const std::string& name) {
  if (name == "resource-open-failure") return 0;
  if (name == "resource-success") return 0x36;
  if (name == "resource-index-low-byte") return 4;
  if (name == "resource-decode-wrap") return 0x10;
  if (name == "resource-unsigned-division") return 0;
  if (name == "resource-positive-dims") return 0x33;
  if (name == "resource-negative-height") return 3;
  if (name == "resource-negative-both") return 0x33;
  if (name == "resource-product-wrap") return 5;
  if (name == "resource-output-wrap") return 0x10;
  if (name == "resource-used-wrap") return 2;
  if (name == "resource-close-failure") return 7;
  if (name == "resource-layout-failure") return 7;
  if (name == "resource-zero-dims") return 5;
  return -1;
}

}  // namespace

int main() {
  using namespace scene_resource_loading_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/scene_resource_loading.tsv");
  if (vectors.size() != 14U) return 10;

  for (const auto& vector : vectors) {
    if (vector.operation != 0x004014F8U) return 11;
    Buffer buffer{};
    const auto row = run(vector, buffer);
    const auto marker = row.find(" result=");
    if (marker == std::string::npos) return 12;
    const auto result = parse_hex(row.substr(marker + 8U, 8U));
    if (result != static_cast<std::uint32_t>(expected_result(vector.name))) {
      return 13;
    }
    if (load_u32(buffer, 0x298U) != parameters(vector)[5] ||
        load_u32(buffer, 0x29cU) != parameters(vector)[6]) return 14;
    if ((row.find("destroy-record;") == std::string::npos) ||
        (row.find("initialize-record;") == std::string::npos)) return 15;
    if (vector.name == "resource-open-failure") {
      if (row.find("decode:") != std::string::npos ||
          row.find("initialize-layout:") != std::string::npos) return 16;
    } else {
      if (row.find("close:") == std::string::npos ||
          row.find("initialize-layout:") == std::string::npos) return 17;
    }
    if (vector.name == "resource-index-low-byte" &&
        row.find("decode:index=00000078:") == std::string::npos) return 18;
    if (vector.name == "resource-unsigned-division" &&
        load_u32(buffer, 4U) != 0x051eb851U) return 19;
    if (vector.name == "resource-output-wrap" &&
        load_u32(buffer, 0xfd0U) != 8U) return 20;
  }
  return 0;
}
