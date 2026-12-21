#include <caocao/native/record_stream_codecs.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iterator>

namespace caocao::native {
namespace {

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint32_t zero_extended_byte(const void* object,
                                 std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

void store_low_byte(void* object, std::size_t offset,
                    std::uint32_t value) noexcept {
  static_cast<std::uint8_t*>(object)[offset] =
      static_cast<std::uint8_t>(value);
}

}  // namespace

std::uint8_t* __fastcall write_unit_state_44f153(
    void* object, void*, std::uint8_t* output) noexcept {
  const auto* const source = static_cast<const std::uint8_t*>(object);
  std::memcpy(output, source, 4U);
  output[4] = source[8];
  output[5] = source[0xC];
  output[6] = source[0xD];
  output[7] = source[0xE];
  output[8] = source[0xF];
  output[9] = source[0x11];
  output[10] = source[4];
  output[11] = source[5];
  output[12] = source[0x500];
  output[13] = source[0x504];
  output[14] = source[0x4FC];
  output[15] = source[0x4FD];
  output += 16U;
  for (std::uint32_t index = 0; index < 0xFAU; ++index) {
    std::memcpy(output, source + 0x19U + index * 5U, 5U);
    output += 5U;
  }
  return output;
}

std::uint8_t* __fastcall read_unit_state_44f384(
    void* object, void*, const std::uint8_t* input) noexcept {
  auto* const destination = static_cast<std::uint8_t*>(object);
  std::memcpy(destination, input, 4U);
  store_u32(destination, 8, input[4]);
  destination[0xC] = input[5];
  destination[0xD] = input[6];
  destination[0xE] = input[7];
  destination[0xF] = input[8];
  destination[0x11] = input[9];
  destination[4] = input[10];
  destination[5] = input[11];
  store_u32(destination, 0x500, input[12]);
  store_u32(destination, 0x504, input[13]);
  store_u32(destination, 0x4FC,
            static_cast<std::uint32_t>(input[14]) +
                static_cast<std::uint32_t>(input[15]) * 0x100U);
  input += 16U;
  for (std::uint32_t index = 0; index < 0xFAU; ++index) {
    std::memcpy(destination + 0x19U + index * 5U, input, 5U);
    input += 5U;
  }
  return const_cast<std::uint8_t*>(input);
}

std::uint8_t* __fastcall write_class_state_442bf6(
    void* object, void*, std::uint8_t* output) noexcept {
  const auto field_0 = load_u32(object, 0x00);
  const auto field_10 = load_u32(object, 0x10);
  const auto field_14 = load_u32(object, 0x14);
  output[0] = static_cast<std::uint8_t>(field_0);
  output[1] = static_cast<std::uint8_t>(field_0 >> 8U);
  output[2] = static_cast<std::uint8_t>(field_10);
  output[3] = static_cast<std::uint8_t>(field_10 >> 8U);
  output[4] = static_cast<std::uint8_t>(field_14);
  output[5] = static_cast<std::uint8_t>(field_14 >> 8U);
  constexpr std::size_t offsets[] = {
      4, 5, 6, 7, 9, 10, 8, 0xB, 0xC, 0xD, 0xE, 0xF,
      0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x20,
  };
  for (std::size_t index = 0; index < std::size(offsets); ++index) {
    output[6U + index] =
        static_cast<const std::uint8_t*>(object)[offsets[index]];
  }
  return output + 0x1AU;
}

std::uint8_t* __fastcall read_class_state_442e26(
    void* object, void*, const std::uint8_t* input) noexcept {
  store_u32(object, 0x00,
            static_cast<std::uint32_t>(input[0]) +
                static_cast<std::uint32_t>(input[1]) * 0x100U);
  store_u32(object, 0x10,
            static_cast<std::uint32_t>(input[2]) +
                static_cast<std::uint32_t>(input[3]) * 0x100U);
  store_u32(object, 0x14,
            static_cast<std::uint32_t>(input[4]) +
                static_cast<std::uint32_t>(input[5]) * 0x100U);
  constexpr std::size_t offsets[] = {
      4, 5, 6, 7, 9, 10, 8, 0xB, 0xC, 0xD, 0xE, 0xF,
      0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E,
  };
  for (std::size_t index = 0; index < std::size(offsets); ++index) {
    static_cast<std::uint8_t*>(object)[offsets[index]] = input[6U + index];
  }
  store_u32(object, 0x20, input[0x19]);
  return const_cast<std::uint8_t*>(input + 0x1AU);
}

}  // namespace caocao::native
