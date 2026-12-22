#pragma once

#include <cstdint>

namespace caocao::native {

std::uint8_t* copy_text_until_line_marker(
    const void* object, std::uint8_t* output,
    const std::uint8_t* source) noexcept;
std::uint8_t* format_radix(std::uint32_t value, std::uint8_t* output,
                                  std::uint32_t radix) noexcept;
std::uint8_t* format_signed_radix_main(std::uint32_t value,
                                        std::uint8_t* output,
                                        std::uint32_t radix) noexcept;
std::uint8_t* format_signed_radix_refresh_action_panel(std::uint32_t value,
                                         std::uint8_t* output,
                                         std::uint32_t radix) noexcept;
char* append_zero_string_append(char* output, const char* source) noexcept;
std::uint32_t scan_option_flags(const char** text) noexcept;
std::int32_t scan_decimal_or_star(const char** text) noexcept;
std::int32_t scan_optional_dot_decimal(const char** text) noexcept;
std::uint32_t scan_single_suffix(const char** text) noexcept;

}  // namespace caocao::native
