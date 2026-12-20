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
  if (vectors.size() != 12U) return 10;
  for (const auto& vector : vectors) {
    Buffer buffer{};
    const auto row = run(vector, buffer);
    if (row.find("result=00000000 buffer=") == std::string::npos) return 11;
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
    } else {
      return 17;
    }
  }
  return 0;
}
