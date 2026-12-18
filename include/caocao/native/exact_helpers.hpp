#pragma once

#include <cstdint>

namespace caocao::native {

std::uint32_t byte_table_426871(std::uint32_t encoded_index) noexcept;
std::uint32_t record_index_42689a(std::uint32_t record_address) noexcept;
std::uint32_t high_nibble_4268aa(std::uint32_t encoded_value) noexcept;
std::uint32_t low_twelve_bits_4268bc(std::uint32_t encoded_value) noexcept;
std::uint32_t record_address_426aa8(std::uint32_t encoded_index) noexcept;
std::uint32_t classify_byte_406906(std::uint32_t value) noexcept;

}  // namespace caocao::native
