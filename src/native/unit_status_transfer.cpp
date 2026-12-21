#include <caocao/native/unit_status_transfer.hpp>

#include <array>
#include <cstddef>

namespace caocao::native {
namespace {

constexpr std::array<std::size_t, 18> kUnitStatusOffsets = {
    0x00, 0x02, 0x04, 0x06, 0x08, 0x0A, 0x0C, 0x0E,
    0x16, 0x18, 0x1A, 0x1C, 0x28, 0x2C, 0x2E, 0x30,
    0x38, 0x3A,
};

}  // namespace

std::uint16_t* __fastcall unpack_unit_status_42a5c3(
    void* destination, void*,
    const std::uint16_t* source) noexcept {
  auto* const destination_bytes = static_cast<std::uint8_t*>(destination);
  for (std::size_t index = 0; index < kUnitStatusOffsets.size(); ++index) {
    const auto value = source[index];
    destination_bytes[kUnitStatusOffsets[index]] =
        static_cast<std::uint8_t>(value);
    destination_bytes[kUnitStatusOffsets[index] + 1U] =
        static_cast<std::uint8_t>(value >> 8U);
  }
  return const_cast<std::uint16_t*>(source) + 0x12;
}

std::uint16_t* __fastcall pack_unit_status_42a766(
    const void* source, void*, std::uint16_t* destination) noexcept {
  const auto* const source_bytes = static_cast<const std::uint8_t*>(source);
  for (std::size_t index = 0; index < kUnitStatusOffsets.size(); ++index) {
    const auto offset = kUnitStatusOffsets[index];
    destination[index] = static_cast<std::uint16_t>(
        source_bytes[offset] |
        (static_cast<std::uint16_t>(source_bytes[offset + 1U]) << 8U));
  }
  return destination + 0x12;
}

}  // namespace caocao::native
