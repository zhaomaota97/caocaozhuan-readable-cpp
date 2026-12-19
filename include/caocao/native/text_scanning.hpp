#pragma once

#include <cstdint>

namespace caocao::native {

std::uint8_t* copy_text_until_line_marker_4179a5(
    const void* object, std::uint8_t* output,
    const std::uint8_t* source) noexcept;
std::uint8_t* format_radix_47fbf4(std::uint32_t value, std::uint8_t* output,
                                  std::uint32_t radix) noexcept;
std::uint8_t* format_signed_radix_47fbc3(std::uint32_t value,
                                        std::uint8_t* output,
                                        std::uint32_t radix) noexcept;
std::uint8_t* format_signed_radix_4758d0(std::uint32_t value,
                                         std::uint8_t* output,
                                         std::uint32_t radix) noexcept;
char* append_zero_string_47fca0(char* output, const char* source) noexcept;
std::uint32_t scan_option_flags_47fd40(const char** text) noexcept;
std::int32_t scan_decimal_or_star_47fda3(const char** text) noexcept;
std::int32_t scan_optional_dot_decimal_47fde2(const char** text) noexcept;
std::uint32_t scan_single_suffix_47fdff(const char** text) noexcept;

}  // namespace caocao::native
