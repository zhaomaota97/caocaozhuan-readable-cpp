#pragma once

#include <cstdint>

namespace caocao::native {

std::uint32_t __fastcall read_status_record_state(void* record) noexcept;
std::uint32_t __fastcall read_status_record_field_04(void* record) noexcept;
std::uint32_t __fastcall read_status_record_field_06(void* record) noexcept;
std::uint32_t __fastcall read_status_record_field_0a(void* record) noexcept;
std::uint32_t __fastcall read_status_record_field_0c(void* record) noexcept;

void __fastcall write_status_record_first_word(void* record,
                                                std::uint16_t value) noexcept;
void __fastcall write_status_record_field_2c(void* record,
                                              std::uint16_t value) noexcept;
void __fastcall write_status_record_state(void* record,
                                           std::uint16_t value) noexcept;

}  // namespace caocao::native
