#include <caocao/native/exact_helpers.hpp>

namespace caocao::native {

std::uint32_t byte_table_426871(std::uint32_t encoded_index) noexcept {
  return (encoded_index & 0xffffU) * 9U + 0x0048B920U;
}

std::uint32_t record_index_42689a(std::uint32_t record_address) noexcept {
  const std::uint32_t difference = record_address - 0x0049CF68U;
  return static_cast<std::uint32_t>(
      static_cast<std::int32_t>(difference) >> 6);
}

std::uint32_t high_nibble_4268aa(std::uint32_t encoded_value) noexcept {
  return encoded_value & 0xffffU & 0xf000U;
}

std::uint32_t low_twelve_bits_4268bc(std::uint32_t encoded_value) noexcept {
  return encoded_value & 0xffffU & 0x0fffU;
}

std::uint32_t record_address_426aa8(std::uint32_t encoded_index) noexcept {
  return ((encoded_index & 0xffffU) << 6) + 0x0049CF68U;
}

std::uint32_t classify_byte_406906(std::uint32_t value) noexcept {
  const std::uint32_t byte = value & 0xffU;
  if (static_cast<std::int32_t>(byte) <= 0x26) return byte / 3U;
  if (byte < 0x35U) return byte - 0x1aU;
  return 0x1bU;
}

}  // namespace caocao::native
