#pragma once

#include <cstdint>

namespace caocao::native {

void* clear_first_u32_403320(void* object) noexcept;
void* clear_first_u32_40b8c0(void* object) noexcept;

void store_u8_40be00(void* object, std::uint32_t value) noexcept;
void store_u8_40be20(void* object, std::uint32_t value) noexcept;
std::uint32_t field_u32_40be40(const void* object) noexcept;

std::uint16_t field_u16_40d261(const void* object) noexcept;
void store_u16_40d277(void* object, std::uint32_t value) noexcept;
void store_u8_40dfb0(void* object, std::uint32_t value) noexcept;
void store_u8_40dff0(void* object, std::uint32_t value) noexcept;
void store_u8_40e010(void* object, std::uint32_t value) noexcept;
void store_u16_40e180(void* object, std::uint32_t value) noexcept;

void store_indexed_u32_4184d1(void* object, std::uint32_t index,
                              std::uint32_t value) noexcept;
void store_u32_4184eb(void* object, std::uint32_t value) noexcept;
std::uint32_t field_u32_418504(const void* object) noexcept;
void store_u32_418518(void* object, std::uint32_t value) noexcept;
std::uint32_t field_u32_418531(const void* object) noexcept;
void* clear_u32_pair_41f980(void* object) noexcept;

std::uint16_t field_u16_42a910(const void* object) noexcept;
std::uint32_t high_nibble_42a930(const void* object) noexcept;
void store_u16_42aa40(void* object, std::uint32_t value) noexcept;
void store_u16_42ac50(void* object, std::uint32_t value) noexcept;
void store_u16_42ad90(void* object, std::uint32_t value) noexcept;
void store_u16_42adb0(void* object, std::uint32_t value) noexcept;
void store_u8_42c410(void* object, std::uint32_t value) noexcept;
void store_u8_443140(void* object, std::uint32_t value) noexcept;

void store_u32_44f960(void* object, std::uint32_t value) noexcept;
void store_u32_453e81(void* object, std::uint32_t value) noexcept;
void store_u8_45ba9e(void* object, std::uint32_t value) noexcept;
std::uintptr_t pointer_offset_461c70(const void* object) noexcept;
std::uintptr_t pointer_offset_461c90(const void* object) noexcept;

void store_u32_46367b(void* object, std::uint32_t value) noexcept;
void store_u32_472880(void* object, std::uint32_t value) noexcept;
void store_u32_4728a0(void* object, std::uint32_t value) noexcept;
void store_u32_472a30(void* object, std::uint32_t value) noexcept;
std::uint32_t nonnegative_472dc0(std::uint32_t value) noexcept;
void store_u32_472fd0(void* object, std::uint32_t value) noexcept;
void store_u32_4730f0(void* object, std::uint32_t value) noexcept;
void* initialize_u32_pair_474ac0(void* object) noexcept;
void store_u32_47c567(void* object, std::uint32_t value) noexcept;
void store_u32_47c57d(void* object, std::uint32_t value) noexcept;
void store_u32_47c593(void* object, std::uint32_t value) noexcept;

}  // namespace caocao::native
