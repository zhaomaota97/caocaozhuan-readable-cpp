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

std::uint32_t field_u32_410950(const void* object) noexcept;
std::uint32_t field_u32_410970(const void* object) noexcept;
std::uint32_t field_u32_410990(const void* object) noexcept;
std::uint32_t field_u32_41a170(const void* object) noexcept;
std::uint8_t field_u8_41c2b0(const void* object) noexcept;
std::uint8_t field_u8_41c2d0(const void* object) noexcept;
std::uint8_t field_u8_41c310(const void* object) noexcept;
std::uint8_t field_u8_41c330(const void* object) noexcept;
std::uint8_t field_u8_41dd70(const void* object) noexcept;
std::uint8_t field_u8_41ddb0(const void* object) noexcept;
std::uint8_t field_u8_41ddf0(const void* object) noexcept;
std::uint8_t field_u8_41df90(const void* object) noexcept;
std::uint8_t field_u8_41dfb0(const void* object) noexcept;
std::uint8_t field_u8_41dfd0(const void* object) noexcept;
std::uint8_t field_u8_41dff0(const void* object) noexcept;
std::uint8_t field_u8_41e010(const void* object) noexcept;
std::uint8_t field_u8_41e030(const void* object) noexcept;
std::uint8_t field_u8_425ab0(const void* object) noexcept;
std::uint8_t field_u8_425ad0(const void* object) noexcept;
std::uint8_t field_u8_425b30(const void* object) noexcept;
std::uint8_t field_u8_425b50(const void* object) noexcept;
std::uint32_t field_u32_425c26(const void* object) noexcept;
std::uint32_t field_u32_425c37(const void* object) noexcept;
std::uint32_t field_u32_4262d2(const void* object) noexcept;
std::uint8_t field_u8_42a950(const void* object) noexcept;
std::uint16_t field_u16_42a990(const void* object) noexcept;
std::uint8_t field_u8_4327a0(const void* object) noexcept;
std::uint8_t field_u8_4327c0(const void* object) noexcept;
std::uint8_t field_u8_43e320(const void* object) noexcept;
std::uint32_t field_u32_44f7b0(const void* object) noexcept;
std::uint8_t field_u8_44f9a0(const void* object) noexcept;
std::uint8_t field_u8_44f9c0(const void* object) noexcept;
std::uint32_t field_u32_451a4f(const void* object) noexcept;
std::uint32_t field_u32_451a60(const void* object) noexcept;
std::uint8_t field_u8_40dfd0(const void* object) noexcept;
std::uint32_t field_u32_40e1d0(const void* object) noexcept;
std::uint32_t field_u32_40fe0e(const void* object) noexcept;
std::uint8_t field_u8_418e10(const void* object) noexcept;
std::uint32_t field_u32_419320(const void* object) noexcept;
std::uint32_t field_u32_455d83(const void* object) noexcept;
std::uint32_t field_u32_45f670(const void* object) noexcept;

std::uint32_t constant_pointer_44f8f0(const void* object) noexcept;
std::uint32_t constant_pointer_472860(const void* object) noexcept;
std::uint32_t constant_pointer_472870(const void* object) noexcept;
std::uint32_t constant_pointer_47b340(const void* object) noexcept;
std::uint32_t constant_pointer_47b400(const void* object) noexcept;

std::uintptr_t pointer_offset_403360(const void* object) noexcept;
std::uintptr_t pointer_offset_41ef20(const void* object) noexcept;
std::uintptr_t pointer_offset_451a71(const void* object) noexcept;
std::uintptr_t pointer_offset_451a82(const void* object) noexcept;

}  // namespace caocao::native
