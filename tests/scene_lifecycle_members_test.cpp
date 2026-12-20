#include "support/scene_lifecycle_members_fixture.hpp"

#include <cstring>
#include <string>

namespace {

template <typename T>
T load(const scene_lifecycle_members_test_support::Buffer& buffer,
       std::size_t offset) {
  T value{};
  std::memcpy(&value, buffer.data() + offset, sizeof(value));
  return value;
}

}  // namespace

int main() {
  using namespace scene_lifecycle_members_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/scene_lifecycle_members.tsv");
  if (vectors.size() != 13U) return 10;
  for (const auto& vector : vectors) {
    Buffer buffer{};
    const auto row = run(vector, buffer);
    if (row.find("result=") == std::string::npos) return 11;
    if (vector.operation == 0x004011F2U) {
      if (row.find("result=" + hex32(vector.word_294)) == std::string::npos) {
        return 12;
      }
      for (std::size_t offset = 0xb4; offset < 0x294; ++offset) {
        if (buffer[offset] != 0) return 13;
      }
      if (load<std::uint32_t>(buffer, 0x294) != 0) return 14;
    } else if (vector.operation == 0x00401425U) {
      bool matched = false;
      for (std::uint32_t index = 0; index < vector.count; ++index) {
        if (vector.slots[index] == vector.target) {
          matched = vector.target != 0;
          break;
        }
      }
      if (row.find("result=" + hex32(matched ? 1U : 0U)) == std::string::npos) {
        return 15;
      }
    } else if (vector.operation == 0x004016ABU) {
      if (buffer[0x319] != 0) return 16;
      for (std::size_t offset = 0x31c; offset < 0xdfc; ++offset) {
        if (buffer[offset] != 0) return 17;
      }
      if (load<std::uint32_t>(buffer, 0xfd0) != 0) return 18;
    } else {
      return 19;
    }
  }
  return 0;
}
