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

void store_u32_4350f0(void* object, std::uint32_t value) noexcept;
void store_u32_435110(void* object, std::uint32_t value) noexcept;
void store_u32_435130(void* object, std::uint32_t value) noexcept;
void store_u32_43e440(void* object, std::uint32_t value) noexcept;
void store_u32_43e460(void* object, std::uint32_t value) noexcept;
void store_u32_451c03(void* object, std::uint32_t value) noexcept;
void store_u32_455d6a(void* object, std::uint32_t value) noexcept;

void store_u8_443100(void* object, std::uint32_t value) noexcept;
void store_u8_443120(void* object, std::uint32_t value) noexcept;
void store_u8_443160(void* object, std::uint32_t value) noexcept;
void store_u8_443180(void* object, std::uint32_t value) noexcept;
void store_u8_44f980(void* object, std::uint32_t value) noexcept;
void store_u8_451ea0(void* object, std::uint32_t value) noexcept;
void store_u8_455d54(void* object, std::uint32_t value) noexcept;
void store_u8_45b850(void* object, std::uint32_t value) noexcept;
void store_u8_45b870(void* object, std::uint32_t value) noexcept;
void store_u8_45b890(void* object, std::uint32_t value) noexcept;
void store_u8_45b8b0(void* object, std::uint32_t value) noexcept;
void store_u8_45b8d0(void* object, std::uint32_t value) noexcept;
void store_u8_45b8f0(void* object, std::uint32_t value) noexcept;

void store_u16_42aa60(void* object, std::uint32_t value) noexcept;
void store_u16_42ac10(void* object, std::uint32_t value) noexcept;
void store_u16_42ac30(void* object, std::uint32_t value) noexcept;
void store_u16_42ac70(void* object, std::uint32_t value) noexcept;
void store_u16_42acb0(void* object, std::uint32_t value) noexcept;
void store_u16_42acd0(void* object, std::uint32_t value) noexcept;
void store_u16_42ad30(void* object, std::uint32_t value) noexcept;
void store_u16_42ad50(void* object, std::uint32_t value) noexcept;
void store_u16_42aef0(void* object, std::uint32_t value) noexcept;
void store_u16_42af10(void* object, std::uint32_t value) noexcept;
void store_u16_42af30(void* object, std::uint32_t value) noexcept;
void store_u16_42af50(void* object, std::uint32_t value) noexcept;

std::uint32_t field_u32_44f920(const void* object) noexcept;
std::uint8_t field_u8_451eb9(const void* object) noexcept;

}  // namespace caocao::native
