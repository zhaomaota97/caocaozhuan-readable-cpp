#include <caocao/native/action_record_stream.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint16_t read_u16(const void* object, std::uint32_t offset) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  return static_cast<std::uint16_t>(
      static_cast<std::uint16_t>(bytes[offset]) |
      (static_cast<std::uint16_t>(bytes[offset + 1U]) << 8U));
}

void write_u32(void* object, std::uint32_t offset,
               std::uint32_t value) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  bytes[offset] = static_cast<std::uint8_t>(value);
  bytes[offset + 1U] = static_cast<std::uint8_t>(value >> 8U);
  bytes[offset + 2U] = static_cast<std::uint8_t>(value >> 16U);
  bytes[offset + 3U] = static_cast<std::uint8_t>(value >> 24U);
}

}  // namespace

std::uint8_t* __fastcall serialize_action_record_408f2e(
    const void* record, void*, std::uint8_t* output) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(record);
  const auto selected = read_u16(record, 4U);
  const auto score = read_u16(record, 0x1CU);

  output[0] = static_cast<std::uint8_t>(selected);
  output[1] = static_cast<std::uint8_t>(selected >> 8U);
  output[2] = bytes[2];
  output[3] = bytes[0x2A];
  output[4] = bytes[0x15];
  output[5] = bytes[0x16];
  output[6] = bytes[0x17];
  output[7] = bytes[0x18];
  output[8] = bytes[0x19];
  output[9] = bytes[0x21];
  output[10] = bytes[0x22];
  output[11] = bytes[0x23];
  output[12] = bytes[0x24];
  output[13] = bytes[0x25];
  output[14] = static_cast<std::uint8_t>(score);
  output[15] = static_cast<std::uint8_t>(score >> 8U);
  output[16] = bytes[0x20];
  output[17] = bytes[0x2B];
  output[18] = bytes[0x2C];
  output[19] = bytes[0x2D];

  auto* cursor = output + 0x14U;
  for (std::uint32_t index = 0; index < 3U; ++index) {
    const auto offset = 0x2EU + index * 3U;
    cursor[0] = bytes[offset];
    cursor[1] = bytes[offset + 1U];
    cursor[2] = bytes[offset + 2U];
    cursor += 3U;
  }
  cursor[0] = bytes[0x27];
  cursor[1] = bytes[0x28];
  cursor[2] = bytes[0x29];
  return cursor + 3U;
}

std::uint8_t* __fastcall deserialize_action_record_409188(
    void* record, void*, const std::uint8_t* input) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(record);
  write_u32(record, 4U, static_cast<std::uint16_t>(
      static_cast<std::uint16_t>(input[0]) |
      (static_cast<std::uint16_t>(input[1]) << 8U)));
  bytes[2] = input[2];
  bytes[0x2A] = input[3];
  bytes[0x15] = input[4];
  bytes[0x16] = input[5];
  bytes[0x17] = input[6];
  bytes[0x18] = input[7];
  bytes[0x19] = input[8];
  bytes[0x21] = input[9];
  bytes[0x22] = input[10];
  bytes[0x23] = input[11];
  bytes[0x24] = input[12];
  bytes[0x25] = input[13];
  write_u32(record, 0x1CU, static_cast<std::uint16_t>(
      static_cast<std::uint16_t>(input[14]) |
      (static_cast<std::uint16_t>(input[15]) << 8U)));
  bytes[0x20] = input[16];
  bytes[0x2B] = input[17];
  bytes[0x2C] = input[18];
  bytes[0x2D] = input[19];

  auto* cursor = const_cast<std::uint8_t*>(input + 0x14U);
  for (std::uint32_t index = 0; index < 3U; ++index) {
    const auto offset = 0x2EU + index * 3U;
    bytes[offset] = cursor[0];
    bytes[offset + 1U] = cursor[1];
    bytes[offset + 2U] = cursor[2];
    cursor += 3U;
  }
  bytes[0x27] = cursor[0];
  bytes[0x28] = cursor[1];
  bytes[0x29] = cursor[2];
  return cursor + 3U;
}

}  // namespace caocao::native
