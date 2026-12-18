#pragma once

#include <cstdint>

namespace caocao::native {

std::uint32_t byte_table_426871(std::uint32_t encoded_index) noexcept;
std::uint32_t record_index_42689a(std::uint32_t record_address) noexcept;
std::uint32_t high_nibble_4268aa(std::uint32_t encoded_value) noexcept;
std::uint32_t low_twelve_bits_4268bc(std::uint32_t encoded_value) noexcept;
std::uint32_t record_address_426aa8(std::uint32_t encoded_index) noexcept;
std::uint32_t classify_byte_406906(std::uint32_t value) noexcept;
std::uint16_t constant_u16_4284bc() noexcept;
std::uint8_t first_byte_40b8b0(const std::uint8_t* object) noexcept;
std::uint32_t constant_pointer_40e230(const void* object) noexcept;
std::uint32_t constant_pointer_40e2b0(const void* object) noexcept;
std::uint32_t constant_pointer_40e450(const void* object) noexcept;
std::uint16_t constant_u16_42a4e7(const void* object) noexcept;

}  // namespace caocao::native
