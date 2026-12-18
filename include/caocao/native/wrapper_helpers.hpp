#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

void* clear_six_stride_and_return_4731ec(void* object) noexcept;
void clear_fixed_six_stride_473160() noexcept;
void* clear_fixed_six_stride_47316a() noexcept;
void fixed_identity_4927f0_4036e0() noexcept;
void fixed_identity_4927f0_4036ea() noexcept;
void fixed_identity_497af8_41feb0() noexcept;
void fixed_identity_497af8_41feba() noexcept;
std::array<std::uint8_t, 0x79> fixed_six_stride_state_snapshot() noexcept;
void set_differential_fixed_six_stride_value(
    std::uint32_t address, std::uint32_t value) noexcept;
void* identity_and_return_44f940(void* object) noexcept;
void* clear_first_u32_and_return_4032b0(void* object) noexcept;
void* identity_offset_four_and_return_418ac0(void* object) noexcept;
void* identity_offset_2cb_and_return_425a90(void* object) noexcept;
void* identity_offset_425_and_return_406580(void* object) noexcept;
void* set_word_ffff_and_clear_byte_42b4b0(void* object) noexcept;
void query_word_bit_44f860(const void* object, std::uint32_t value) noexcept;
void query_word_bit_44f7d0(const void* object, std::uint32_t value) noexcept;
std::uint32_t small_record_entry_40beb8(std::uint32_t index) noexcept;

}  // namespace caocao::native
