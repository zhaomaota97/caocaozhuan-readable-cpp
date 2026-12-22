#include "support/icon_image_list_fixture.hpp"

#include <bit>
#include <cstdint>
#include <string>

namespace {

std::int32_t wrapping_add(std::int32_t value, std::int32_t amount) noexcept {
  return std::bit_cast<std::int32_t>(
      std::bit_cast<std::uint32_t>(value) +
      std::bit_cast<std::uint32_t>(amount));
}

std::string expected_output(
    const icon_image_list_test_support::Vector& vector) {
  using icon_image_list_test_support::hex32;
  std::string events;
  if (vector.receiver_value != 0U) {
    events = "destroyold=" + hex32(vector.receiver_value) + ";";
  }
  const auto size = vector.size_kind == 0
      ? 0x10 : vector.size_kind == 1 ? 0x20 : vector.size_kind;
  const auto flags = vector.masked == 0U ? 0xFEU : 0xFFU;
  events += "create=" + std::to_string(size) + ":" +
      std::to_string(size) + ":" + hex32(flags) + ":" +
      std::to_string(vector.count) + ":" +
      std::to_string(vector.count) + ";";
  if (vector.create_result == 0U) events += "error=00486ef0;";

  const auto start = wrapping_add(vector.first_resource, -100);
  const auto end = wrapping_add(vector.count, start);
  for (auto index = start; index < end; index = wrapping_add(index, 1)) {
    const auto resource_id = vector.size_kind <= 1
        ? static_cast<std::uint32_t>(vector.size_kind) + 100U +
            std::bit_cast<std::uint32_t>(index) * 2U
        : static_cast<std::uint32_t>(index) + 100U;
    events += "load=module=" + hex32(vector.module) +
        ":id=" + hex32(resource_id) +
        ":result=" + hex32(vector.load_result) + ";";
    void* mask = nullptr;
    std::uint32_t mask_value = 0;
    if (vector.masked != 0U) {
      mask_value = 0xA0000000U;
      mask = reinterpret_cast<void*>(static_cast<std::uintptr_t>(mask_value));
      events += "mask=value=00000000:result=" + hex32(mask_value) + ";";
    }
    const auto color = 0xB0000000U;
    events += "color=" + hex32(color) + ";";
    events += "add=list=" + hex32(vector.create_result) +
        ":color=" + hex32(color) + ":mask=" + hex32(mask_value) + ";";
    events += "destroysurface;";
  }
  events += "destroysurfacecontainer;";
  return "name=" + vector.name + " result=" +
      hex32(vector.create_result) + " receiver=" +
      hex32(vector.create_result) + " events=" + events;
}

}  // namespace

int main() {
  const auto vectors = icon_image_list_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/icon_image_list.tsv");
  if (vectors.size() != 12U) return 10;
  for (const auto& vector : vectors) {
    if (icon_image_list_test_support::run(vector) !=
        expected_output(vector)) {
      return 11;
    }
  }
  return 0;
}
