#include "support/startup_object_initialization_fixture.hpp"

#include <cstring>

namespace {

template <typename T>
T load(const startup_object_initialization_test_support::Buffer& buffer,
       std::size_t offset) {
  T value{};
  std::memcpy(&value, buffer.data() + offset, sizeof(value));
  return value;
}

}  // namespace

int main() {
  using namespace startup_object_initialization_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_object_initialization.tsv");
  if (vectors.size() != 39U) return 10;
  for (const auto& vector : vectors) {
    Buffer buffer{};
    const auto row = run(vector, buffer);
    if (vector.operation == 0x004033B0U) {
      if (load<std::uint8_t>(buffer, 0) != 0 ||
          load<std::uint32_t>(buffer, 4) != 0x32 ||
          load<std::uint32_t>(buffer, 0x294) != 0) return 12;
      for (std::size_t offset = 0xb4; offset < 0x294; ++offset) {
        if (buffer[offset] != 0) return 13;
      }
    } else if (vector.operation == 0x00401265U) {
      if (load<std::uint32_t>(buffer, 0x298) != 0 ||
          load<std::uint32_t>(buffer, 0x29c) != 0 ||
          load<std::uint32_t>(buffer, 0x2a0) != 0 ||
          load<std::uint8_t>(buffer, 0x2a4) != 0 ||
          load<std::uint8_t>(buffer, 0x319) != 0 ||
          load<std::uint32_t>(buffer, 0xfd0) != 0) return 14;
      for (std::size_t offset = 0x31c; offset < 0xfd0; ++offset) {
        if (buffer[offset] != 0) return 15;
      }
    } else if (vector.operation == 0x00403510U) {
      if (load<std::uint32_t>(buffer, 8) != 0 ||
          load<std::uint8_t>(buffer, 0x1c) != 0 ||
          load<std::uint32_t>(buffer, 0x20) != 0x32 ||
          load<std::uint8_t>(buffer, 0x30) != 0xff ||
          load<std::uint8_t>(buffer, 0x58) != 0 ||
          load<std::uint32_t>(buffer, 0x5c) != 0xfffffc18U ||
          load<std::uint32_t>(buffer, 0x60) != 0xfffffc18U) return 16;
    } else if (vector.operation == 0x00401000U) {
      const auto cursor = load<std::uint32_t>(buffer, 0x294);
      if (vector.name == "allocation-empty" && cursor != 0x14U) return 17;
      if (vector.name == "allocation-mixed" && cursor != 0xc46U) return 18;
      if (vector.name == "allocation-full-tables" &&
          cursor != 0x394f4U) return 19;
      if (vector.name == "allocation-already-initialized" &&
          cursor == 0U) return 20;
    } else if (vector.operation == 0x00401386U) {
      const auto count = load<std::uint8_t>(buffer, 0x319);
      if (vector.name == "registration-empty" && count != 1U) return 21;
      if (vector.name == "registration-last-slot" && count != 0x75U) return 22;
      if (vector.name == "registration-full" && count != 0x75U) return 23;
      if (vector.name == "registration-failure" && count != 0U) return 24;
      if (vector.name == "registration-count-two" && count != 3U) return 25;
      if (vector.name == "registration-failure" &&
          load<std::uint32_t>(buffer, 0xdfc) != 0U) return 26;
    } else if (vector.operation == 0x004017AFU) {
      if (vector.name == "scene-sort-empty" &&
          load<std::uint8_t>(buffer, 0x2a4) != 0U) return 27;
    } else if (vector.operation == 0x004018BDU) {
      const auto count = load<std::uint8_t>(buffer, 0x2a4);
      if (vector.name == "scene-collision-positive" &&
          (count != 1U || load<std::uint32_t>(buffer, 0xa5c) != 1U)) return 28;
      if ((vector.name == "scene-collision-zero-width" ||
           vector.name == "scene-collision-negative-width") &&
          (load<std::uint32_t>(buffer, 0xa5c) != 0U ||
           load<std::uint32_t>(buffer, 0xa60) != 0U)) return 29;
      if (vector.name == "scene-collision-overflow" &&
          (load<std::uint32_t>(buffer, 0xa5c) != 0U ||
           load<std::uint32_t>(buffer, 0xa60) != 1U)) return 30;
      if (vector.name == "scene-collision-full" &&
          (load<std::uint32_t>(buffer, 0xa5c) != 1U ||
           load<std::uint32_t>(buffer, 0xa5c + 0x73U * 4U) != 1U)) return 31;
    } else if (vector.operation == 0x004019A4U) {
      if (vector.name == "scene-add-fits" &&
          (load<std::uint8_t>(buffer, 0x2a4) != 5U ||
           load<std::uint32_t>(buffer, 0x2a0) != 36U ||
           load<std::uint32_t>(buffer, 0xc34) != 0x64U ||
           load<std::uint32_t>(buffer, 0xc38) != 0x70U ||
           load<std::uint32_t>(buffer, 0xc3c) != 0x7cU)) return 32;
      if (vector.name == "scene-add-clamped" &&
          (load<std::uint8_t>(buffer, 0x2a4) != 0x74U ||
           load<std::uint32_t>(buffer, 0x2a0) != 48U)) return 33;
      if (vector.name == "scene-add-capacity-full" &&
          (load<std::uint8_t>(buffer, 0x2a4) != 0x74U ||
           load<std::uint32_t>(buffer, 0x2a0) != 0U)) return 34;
      if (vector.name == "scene-add-allocations" &&
          (load<std::uint8_t>(buffer, 0x2a4) != 4U ||
           load<std::uint8_t>(buffer, 0x319) != 2U ||
           load<std::uint32_t>(buffer, 0x2a0) != 0U ||
           load<std::uint32_t>(buffer, 0xc34) != 0x12345000U ||
           load<std::uint32_t>(buffer, 0xc38) != 0x12345000U)) return 35;
      if (vector.name == "scene-add-allocation-failure" &&
          (load<std::uint8_t>(buffer, 0x2a4) != 3U ||
           load<std::uint8_t>(buffer, 0x319) != 1U ||
           load<std::uint32_t>(buffer, 0xc34) != 0x12345000U ||
           load<std::uint32_t>(buffer, 0xc38) != 0U)) return 36;
      if (vector.name == "scene-add-capacity-split" &&
          (load<std::uint8_t>(buffer, 0x2a4) != 4U ||
           load<std::uint8_t>(buffer, 0x319) != 2U ||
           load<std::uint32_t>(buffer, 0x2a0) != 982U ||
           load<std::uint32_t>(buffer, 0xc30) != 0x41aU ||
           load<std::uint32_t>(buffer, 0xc34) != 0x66666666U)) return 37;
      if (vector.name == "scene-add-wrapped-used" &&
          (load<std::uint8_t>(buffer, 0x2a4) != 1U ||
           load<std::uint32_t>(buffer, 0x2a0) != 0x80000000U ||
           load<std::uint32_t>(buffer, 0xc2c) != 0x7fffffffU)) return 38;
      if (vector.name == "scene-add-negative-tile" &&
          (load<std::uint8_t>(buffer, 0x2a4) != 1U ||
           load<std::uint32_t>(buffer, 0x2a0) != 0xfffffffcU ||
           load<std::uint32_t>(buffer, 0xc2c) != 0U)) return 39;
    } else {
      return 17;
    }
  }
  return 0;
}
